#pragma once

// Included by their bare names so they resolve through ImLib's SYSTEM include directory: warnings inside the ImGui and
// ImPlot headers are then not reported for Velyra targets. Via <VelyraCore/ImGui/...> they would be found through the
// regular VelyraCore include directory and count as our own code.
#include <imgui.h>
#include <implot.h>
#include <imgui_stdlib.h>
