#pragma once
#include "SRU/util.hpp"

// Smooth camera class. MUST be updated every frame with update().
struct SRUCamera {
   SRUCamera() = default;
   SRUCamera(Rectangle view);
   SRUCamera(Vector2 offset, Vector2 target, float zoom);

   // Getters

   Rectangle getBoundaries() const;
   Vector2 screenToWorld(Vector2 point) const;
   Vector2 worldToScreen(Vector2 point) const;
   Vector2 clampPoint(Vector2 point) const;

   constexpr operator Camera2D &() {
      return camera;
   }

   constexpr operator const Camera2D &() const {
      return camera;
   }

   // Update

   void shake(float strength, float duration, float frequency = 20.0f);
   void snap();
   void update(float dt);

   // Functions for quickly implementing movement and zooming. By default you'll
   // probably want to pass WASD and GetMouseWheelMove(). The camera speed scales
   // with camera zoom, so the same distance is always covered.
   void moveAround(int up, int down, int left, int right, float speed, float dt);
   void zoomInOut(float delta, float speed, float dt);

   // Members

   Camera2D camera = {V2(), V2(), 0.0f, 1.0f};
   Rectangle boundaries = R4(); // boundaries, which the camera should not go outside of

   Vector2 offset = V2();
   Vector2 position = V2();
   Vector2 current = V2();
   Vector2 shakeOffset = V2();

   float zoom = 1.0f; // target zoom
   float smoothSpeed = 0.0f; // smoothing for camera movement
   float zoomSpeed = 0.0f; // zoom smoothing speed
   float zoomMin = 0.0f; // minimum zoom
   float zoomMax = 0.0f; // maximum zoom

   float shakeStrength = 0.0f;
   float shakeFrequency = 0.0f;
   float shakeTimer = 0.0f;
   float lastShakeUpdate = 0.0f;
};
