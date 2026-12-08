#include "SRU/camera.hpp"
#include "SRU/random.hpp"
#include "SRU/render.hpp"

// Constructors

SRUCamera::SRUCamera(Rectangle view) {
   camera.offset = getWindowSize() / 2.0f;
   camera.target = R4origin(view, CENTER);
   camera.zoom = fminf(GetScreenWidth() / view.width, GetScreenHeight() / view.height);
   snap();
}

SRUCamera::SRUCamera(Vector2 offset, Vector2 target, float zoom) {
   this->offset = offset;
   this->position = target;
   this->zoom = zoom;
   snap();
}

// Getters

Rectangle SRUCamera::getBoundaries() const {
   return R4(GetScreenToWorld2D(V2(), camera), getWindowSize() / camera.zoom);
}

Vector2 SRUCamera::screenToWorld(Vector2 point) const {
   return GetScreenToWorld2D(point, camera);
}

Vector2 SRUCamera::worldToScreen(Vector2 point) const {
   return GetWorldToScreen2D(point, camera);
}

Vector2 SRUCamera::clampPoint(Vector2 point) const {
   if (boundaries.width <= 0.0f || boundaries.height <= 0.0f) {
      return point;
   }
 
   Vector2 window = getWindowSize();
   float minX = boundaries.x + offset.x / camera.zoom;
   float maxX = boundaries.x + boundaries.width - (window.x - offset.x) / camera.zoom;
   float minY = boundaries.y + offset.y / camera.zoom;
   float maxY = boundaries.y + boundaries.height - (window.y - offset.y) / camera.zoom;
 
   point.x = (minX > maxX ? (minX + maxX) * 0.5f : Clamp(point.x, minX, maxX));
   point.y = (minY > maxY ? (minY + maxY) * 0.5f : Clamp(point.y, minY, maxY));
   return point;
}

// Update

void SRUCamera::shake(float strength, float duration, float frequency) {
   shakeStrength = strength;
   shakeDuration = duration;
   shakeTimer = duration;
   shakeInterval = (frequency > 0.0f ? 1.0f / frequency : 0.0f);
   shakeTimer = shakeInterval;
}

void SRUCamera::snap() {
   if (zoomMin > 0.0f) zoom = fmaxf(zoom, zoomMin);
   if (zoomMax > 0.0f) zoom = fminf(zoom, zoomMax);
   camera.zoom = zoom;
   camera.rotation = 0.0f;
   position = clampPoint(position);
   current = position;
   camera.target = current;
   camera.offset = offset;
}

void SRUCamera::update(float dt) {
   // Camera zoom
   if (zoomMin > 0.0f) zoom = fmaxf(zoom, zoomMin);
   if (zoomMax > 0.0f) zoom = fminf(zoom, zoomMax);
   zoom = fmaxf(zoom, 0.001f); // zoom cannot be zero

   if (zoomSpeed > 0.0f) {
      camera.zoom = Lerp(camera.zoom, zoom, 1.0f - expf(-zoomSpeed * dt));
      camera.zoom = (fabsf(camera.zoom - zoom) < 0.0001f ? zoom : camera.zoom);
   }
   else {
      camera.zoom = zoom;
   }

   // Boundaries
   position = clampPoint(position);
   current = (smoothSpeed > 0.0f ? Vector2Lerp(current, position, 1.0f - expf(-smoothSpeed * dt)) : position);
   current = clampPoint(current);
   camera.target = current;

   // Camera shake
   if (shakeTimer > 0.0f) {
      shakeTimer = fmaxf(shakeTimer - dt, 0.0f);
      shakeTick += dt;

      if (shakeTick >= shakeInterval) {
         shakeTick -= shakeInterval;
         float angle = randomFloat(0.0f, 2.0f * PI);
         float falloff = (shakeDuration > 0.0f ? shakeTimer / shakeDuration : 0.0f);
         shakeOffset = V2(cosf(angle), sinf(angle)) * (shakeStrength * falloff);
      }

      if (shakeTimer <= 0.0f) {
         shakeOffset = V2();
      }
   }
   camera.offset = offset + shakeOffset;
}

void SRUCamera::moveAround(int up, int down, int left, int right, float speed, float dt) {
   Vector2 direction = Vector2Normalize(V2(right - left, down - up));
   position += direction * (speed * dt / camera.zoom);
}

void SRUCamera::zoomInOut(float delta, float speed, float dt) {
   zoom *= expf(delta * speed * dt);
}
