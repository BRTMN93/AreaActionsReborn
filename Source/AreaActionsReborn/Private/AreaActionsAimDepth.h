#pragma once

#include "CoreMinimal.h"

#if !UE_SERVER

#include "SceneViewExtension.h"

class FRHIGPUTextureReadback;

// How far away the picture is under the crosshair. A machine's collision is a handful of boxes and its mesh has no triangles the processor
// can read, so a trace stops up to metres before or behind what the player sees; the depth the frame was drawn with does not. The four
// pixels around the camera's axis are copied out of every frame and arrive two or three frames later, without waiting for the graphics card
class FAreaActionsAimDepth final : public FWorldSceneViewExtension
{
public:
	struct FSeen
	{
		FVector From = FVector::ZeroVector;
		FVector Along = FVector::ForwardVector;
		// Along the axis (cm); 0 when nothing was read yet
		double Distance = 0.0;
	};

	FAreaActionsAimDepth(const FAutoRegister& AutoRegister, UWorld* InWorld);
	virtual ~FAreaActionsAimDepth() override;

	// What the pictures of the newest view say
	FSeen GetSeen() const;

	virtual void PostRenderBasePassDeferred_RenderThread(FRDGBuilder& GraphBuilder, FSceneView& View, const FRenderTargetBindingSlots& RenderTargets,
		TRDGUniformBufferRef<FSceneTextureUniformParameters> SceneTextures) override;

private:
	struct FSlot
	{
		TUniquePtr<FRHIGPUTextureReadback> Readback;
		FSeen Seen;
		// The axis between the four pixels, and the view's change from device depth to distance
		FVector2f Part = FVector2f::ZeroVector;
		FVector4f ToDistance = FVector4f::Zero();
		uint32 Order = 0;
		bool bWaiting = false;
	};
	// Render thread only
	FSlot Slots[4];
	uint32 Asked = 0, Read = 0;
	// The last readings of the same view, the newest at Read % Kept, and how far (in pixels) the axis was from the middle of the pixel taken
	static constexpr uint32 Kept = 32;
	struct FReading
	{
		FSeen Seen;
		float Off = 0.0f;
		uint32 Order = 0;
	};
	FReading Readings[Kept];

	mutable FCriticalSection Lock;
	FSeen Newest;
};

#endif
