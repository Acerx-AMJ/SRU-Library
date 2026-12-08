#pragma once
#include "SRU/util.hpp"

struct SRUCamera {
   // Constructors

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
   void moveAround(int up, int down, int left, int right, float speed, float dt);
   void zoomInOut(float delta, float speed, float dt);

   // Members

   Camera2D camera = {V2(), V2(), 0.0f, 1.0f};
   Rectangle boundaries = R4();

   Vector2 offset = V2();
   Vector2 position = V2();
   Vector2 current = V2();
   Vector2 shakeOffset = V2();

   float zoom = 1.0f;
   float smoothSpeed = 0.0f;
   float zoomSpeed = 0.0f;
   float zoomMin = 0.0f;
   float zoomMax = 0.0f;

   float shakeStrength = 0.0f;
   float shakeDuration = 0.0f;
   float shakeInterval = 0.0f;
   float shakeTimer = 0.0f;
   float shakeTick = 0.0f;
};
