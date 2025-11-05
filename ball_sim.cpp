#include "raylib.h"
#include <cmath>
#include <vector>
using namespace std;
struct BALL {
  Vector2 position;
  Vector2 velocity;
  float radius;
  Color color;
};

const int screenWidth = 800;
const int screenHeight = 600;
const float gravity = 400.0f;
const float elasticity = 0.8f;

int main() {
  InitWindow(screenWidth, screenHeight,
             "Physiscs Simulation : Gravity and Bounce");
  SetTargetFPS(60);
  vector<BALL> balls;
  while (!WindowShouldClose()) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      BALL newBall;
      newBall.position = GetMousePosition();
      newBall.velocity = {(float)GetRandomValue(-200, 200),
                          (float)GetRandomValue(-200, 0)};
      newBall.radius = GetRandomValue(10, 70);
      newBall.color = {(unsigned char)GetRandomValue(50, 255),
                       (unsigned char)GetRandomValue(50, 255),
                       (unsigned char)GetRandomValue(50, 255), 255};
      balls.push_back(newBall);
    }
    for (size_t i = 0; i < balls.size(); i++) {
      BALL &ball = balls[i];
      ball.velocity.y += gravity * GetFrameTime();

      ball.position.x += ball.velocity.x * GetFrameTime();
      ball.position.y += ball.velocity.y * GetFrameTime();

      if (ball.position.y + ball.radius >= screenHeight) {
        ball.position.y = screenHeight - ball.radius;
        ball.velocity.y *= -elasticity;
      }

      if (ball.position.x - ball.radius <= 0 ||
          ball.position.x + ball.radius >= screenWidth) {
        ball.velocity.x *= -elasticity;
        if (ball.position.x - ball.radius <= 0)
          ball.position.x = ball.radius;
        if (ball.position.x + ball.radius >= screenWidth)
          ball.position.x = screenWidth - ball.radius;
      }
      for (size_t j = i + 1; j < balls.size(); j++) {
        BALL other = balls[j];
        Vector2 delta = {other.position.x - ball.position.x,
                         other.position.y - ball.position.y};

        float distance = sqrt(delta.x * delta.x + delta.y * delta.y);
        float overlap = ball.radius + other.radius - distance;

        if (overlap > 0) {
          Vector2 collisionNormal = {delta.x / distance, delta.y / distance};
          ball.position.x -= collisionNormal.x * overlap / 2;
          ball.position.y -= collisionNormal.y * overlap / 2;
          other.position.x += collisionNormal.x * overlap / 2;
          other.position.y += collisionNormal.y * overlap / 2;

          Vector2 relativeVelocity = {other.velocity.x - ball.velocity.x,
                                      other.velocity.y - ball.velocity.y};

          float velocityAlongNormal = relativeVelocity.x * collisionNormal.x +
                                      relativeVelocity.y * collisionNormal.y;

          if (velocityAlongNormal < 0) {
            float impulse = (-(1 + elasticity) * velocityAlongNormal) / 2;
            Vector2 impulseVector = {collisionNormal.x * impulse,
                                     collisionNormal.y * impulse};

            ball.velocity.x -= impulseVector.x;
            ball.velocity.y -= impulseVector.y;
            other.velocity.x += impulseVector.x;
            other.velocity.y += impulseVector.y;
          }
        }
      }
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawText("Click", 10, 10, 20, DARKGRAY);

    for (const BALL &ball : balls) {
      DrawCircleV(ball.position, ball.radius, ball.color);
    }
    EndDrawing();
  }

  CloseWindow();

  return 0;
}
