#pragma once

#include "imgui.h"
#include "imgui_internal.h"
#include "imgizmo_internal.h"

#ifndef IMGIZMO_API
#define IMGIZMO_API
#endif

//-----------------------------------------------------------------------------
// [SECTION] Forward declarations, flags and enums
//-----------------------------------------------------------------------------

typedef int ImGizmoAxis; //  -> enum ImGizmoAxis_ // Flags: for redefining axis to your engine

enum ImGizmoAxis_ {
    ImGizmoAxis_Forward = 0,  // Default
    ImGizmoAxis_Backward = 1, // Default
    ImGizmoAxis_Up = 2,       // Default
    ImGizmoAxis_Down = 3,     // Default
    ImGizmoAxis_Left = 4,     // Default
    ImGizmoAxis_Right = 5,    // Default
};

//-----------------------------------------------------------------------------
// [SECTION] ImGizmoSpace
//-----------------------------------------------------------------------------

struct ImGizmoSpace
{
    ImGuiID ID;
    ImGizmoMatrix* viewMatrix;
    ImGizmoMatrix* projMatrix;
    ImDrawList* drawList;
    ImRect frameRect;
    const char* hoverID = nullptr;
    const char* activeID = nullptr;
    float nearClip = 0.1f;
    float farClip = 100.0f;
};

//-----------------------------------------------------------------------------
// [SECTION] ImGizmoContext
//-----------------------------------------------------------------------------

struct ImGizmoContext
{
    ImGizmoSpace* currentSpace;
    ImVector<ImGizmoVec3> positionOffsets;
    ImVector<ImGizmoRotation> rotationOffsets;
};

namespace ImGizmo {

//-----------------------------------------------------------------------------
// [SECTION] Context
//-----------------------------------------------------------------------------

    IMGIZMO_API ImGizmoContext* CreateContext();
    IMGIZMO_API void DestroyContext(ImGizmoContext* context = nullptr);
    IMGIZMO_API ImGizmoContext* GetCurrentContext();
    IMGIZMO_API void SetCurrentContext(ImGizmoContext* context);

//-----------------------------------------------------------------------------
// [SECTION] Begin/End Space
//-----------------------------------------------------------------------------

    bool BeginSpace(const char* id, const float* viewMatrix, const float* projectionMatrix);
    void EndSpace();

//-----------------------------------------------------------------------------
// [SECTION] Gizmo Functions
//-----------------------------------------------------------------------------

    bool Point(const char* id, const float* x, const float* y, const float* z);
    void TranslateGizmo(const char* id, float* x, float* y, float* z);
}
