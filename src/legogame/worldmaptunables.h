#pragma once
// The tunables of the map of the hub. Twelve objects of the exe carry a copy of these, used or not.
// Needs VuVec; each compiland has the view of it that it was built with.

static f32 WorldMapZoomPlaybackMax = 0.5f;
static f32 WorldMapZoomPlaybackMin = 0.4f;
static f32 WorldMapZoomTime = 2.0f;
static f32 WorldMapFadeOutTime = 1.0f;
static VuVec WorldMapScreenLimit(1.0f, 1.0f, 0.0f, 1.0f);
static f32 WorldMapPointerRadius = 0.075f;
static f32 WorldMapFadeTime = 4.0f;
