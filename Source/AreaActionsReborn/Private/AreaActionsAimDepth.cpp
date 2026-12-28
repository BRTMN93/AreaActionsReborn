#include "AreaActionsAimDepth.h"

#if !UE_SERVER

#include "FXRenderingUtils.h"
#include "RenderGraphUtils.h"
#include "RHIGPUReadback.h"
#include "SceneRenderTargetParameters.h"
#include "SceneView.h"
#include "ScreenPass.h"

FAreaActionsAimDepth::FAreaActionsAimDepth(const FAutoRegister& AutoRegister, UWorld* InWorld) : FWorldSceneViewExtension(AutoRegister, InWorld)
{
}

FAreaActionsAimDepth::~FAreaActionsAimDepth()
{
}

FAreaActionsAimDepth::FSeen FAreaActionsAimDepth::GetSeen() const
{
	FScopeLock Guard(&Lock);
	return Newest;
}

void FAreaActionsAimDepth::PostRenderBasePassDeferred_RenderThread(FRDGBuilder& GraphBuilder, FSceneView& View, const FRenderTargetBindingSlots& RenderTargets,
	TRDGUniformBufferRef<FSceneTextureUniformParameters> SceneTextures)
{
	// The player's own view, not a minimap's or a camera's picture
	if (!View.bIsGameView || View.bIsSceneCapture || !View.IsPerspectiveProjection() || !SceneTextures)
	{
		return;
	}
	for (FSlot& Slot : Slots)
	{
		if (!Slot.bWaiting || !Slot.Readback->IsReady())
		{
			continue;
		}
		Slot.bWaiting = false;
		int32 Pitch = 0;
		const float* Pixels = static_cast<const float*>(Slot.Readback->Lock(Pitch));
		if (Pixels && Slot.Order > Read)
		{
			const float Z[4] = { Pixels[0], Pixels[1], Pixels[Pitch], Pixels[Pitch + 1] };
			const auto ToDistance = [&Slot](float Device) { return static_cast<double>(Device * Slot.ToDistance.X + Slot.ToDistance.Y + 1.0f / FMath::Max(1.0e-12f, Device * Slot.ToDistance.Z - Slot.ToDistance.W)); };
			double Low = TNumericLimits<double>::Max(), High = 0.0;
			for (const float Each : Z)
			{
				Low = FMath::Min(Low, ToDistance(Each));
				High = FMath::Max(High, ToDistance(Each));
			}
			const float Off = FVector2f(FMath::Min(Slot.Part.X, 1.0f - Slot.Part.X), FMath::Min(Slot.Part.Y, 1.0f - Slot.Part.Y)).Size();
			// Device depth is linear over a flat surface; across an edge, or with the axis next to a pixel's middle, that pixel counts
			const bool bFlat = Off > 0.25f && High - Low <= 10.0 + Low * 0.01;
			const float Device = bFlat ? FMath::BiLerp(Z[0], Z[1], Z[2], Z[3], Slot.Part.X, Slot.Part.Y) : Z[(Slot.Part.X >= 0.5f ? 1 : 0) + (Slot.Part.Y >= 0.5f ? 2 : 0)];
			Slot.Seen.Distance = ToDistance(Device);
			Read = Slot.Order;
			// A pixel 100 m away is 10 to 20 cm wide, and the antialiasing moves the pixels a little every frame: while the player holds
			// still, the reading whose pixel was the nearest to the axis is the best one
			Readings[Read % Kept] = { Slot.Seen, Off, Read };
			const FReading* Best = &Readings[Read % Kept];
			for (const FReading& Each : Readings)
			{
				const bool bSameView = Each.Order > 0 && Each.Order + Kept > Read && Each.Seen.From.Equals(Slot.Seen.From, 1.0) && Each.Seen.Along.Equals(Slot.Seen.Along, 1.0e-4);
				Best = bSameView && Each.Off < Best->Off ? &Each : Best;
			}
			FScopeLock Guard(&Lock);
			Newest = Best->Seen;
		}
		Slot.Readback->Unlock();
	}
	FSlot* Free = nullptr;
	for (FSlot& Slot : Slots)
	{
		Free = Slot.bWaiting ? Free : &Slot;
	}
	FRDGTextureRef Depth = SceneTextures->GetContents()->SceneDepthTexture;
	const FIntRect Rect = UE::FXRenderingUtils::GetRawViewRectUnsafe(View);
	if (!Free || !Depth || Rect.Width() < 4 || Rect.Height() < 4)
	{
		return;
	}
	// Where the camera's axis is in the picture: the middle, moved by the frame's own shift for the antialiasing
	const FMatrix& Projection = View.ViewMatrices.GetProjectionMatrix();
	const double X = Rect.Min.X + (1.0 + Projection.M[2][0]) * 0.5 * Rect.Width() - 0.5, Y = Rect.Min.Y + (1.0 - Projection.M[2][1]) * 0.5 * Rect.Height() - 0.5;
	const FIntPoint First(FMath::Clamp(FMath::FloorToInt32(X), Rect.Min.X, Rect.Max.X - 2), FMath::Clamp(FMath::FloorToInt32(Y), Rect.Min.Y, Rect.Max.Y - 2));
	const FIntPoint Size(2, 2);
	FRDGTextureRef Copy = GraphBuilder.CreateTexture(FRDGTextureDesc::Create2D(Size, PF_R32_FLOAT, FClearValueBinding::Black, TexCreate_RenderTargetable | TexCreate_ShaderResource), TEXT("AreaActionsAimDepth"));
	AddDrawTexturePass(GraphBuilder, FScreenPassViewInfo(View.GetFeatureLevel()), Depth, Copy, First, FIntPoint::ZeroValue, Size);
	if (!Free->Readback)
	{
		Free->Readback = MakeUnique<FRHIGPUTextureReadback>(TEXT("AreaActionsAimDepth"));
	}
	Free->Seen.From = View.ViewMatrices.GetViewOrigin();
	Free->Seen.Along = View.GetViewDirection();
	Free->Part = FVector2f(static_cast<float>(FMath::Clamp(X - First.X, 0.0, 1.0)), static_cast<float>(FMath::Clamp(Y - First.Y, 0.0, 1.0)));
	Free->ToDistance = View.InvDeviceZToWorldZTransform;
	Free->Order = ++Asked;
	Free->bWaiting = true;
	AddEnqueueCopyPass(GraphBuilder, Free->Readback.Get(), Copy);
}

#endif
