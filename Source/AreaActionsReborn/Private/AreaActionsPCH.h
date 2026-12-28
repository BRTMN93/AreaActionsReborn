#pragma once

// The game is built without multi-GPU support, while the engine's build rules turn it on for every Windows target. With it the render
// headers ask for a variable the game does not have, so the module does not load, and FRHIGPUTextureReadback, FRDGPass and FRDGBuilder
// get another layout than the game's. This has to come before the first header of the engine. The editor is built with it
#if !WITH_EDITOR
#undef WITH_MGPU
#define WITH_MGPU 0
#endif

#include "EngineSharedPCH.h"
