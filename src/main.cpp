#include <raylib.h>
#include <raymath.h>
#include <vector>
#include <array>
#include <string>
#include "IUpdatable.h"
#include "IRendable.h"
#include "Ball.h"
#include "Paddle.h"
#include "InputHandler.h"
#include "PongGameManager.h"

int main() {
    //ê›íËíl
    const int screenWidth = 960;
    const int screenHeight = 540;
    const int frameRate = 60;
    const std::string windowName = "Pong";

    InitWindow(screenWidth, screenHeight, windowName.c_str());
    SetTargetFPS(frameRate);

    const int halfScreenWidht = screenWidth / 2;
    const int halfScreenHeight = screenHeight / 2;

    const int maxScore = 7;
    const float textY = screenHeight * 0.10f;
    const Vector2 playerOneScoreTextPos = {screenWidth * 0.35f, textY};
    const Vector2 playerTwoScoreTextPos = {screenWidth * 0.65f, textY};
    const Vector2 infoTextPos = {screenWidth * 0.50f, textY};
    const int scoreFontSize = 100;
    const int infoTextFontSize = 50;

    const int ballSize = 10;
    const int ballSpeed = 300;

    const int paddleWidth = 10;
    const int paddleHeight = 50;
    const int paddleSpeed = 600;
    const float playerOnePos = screenWidth / 5; 
    const float playerTwoPos = screenWidth - playerOnePos;

    std::vector<IRendable*> rendables;
    std::vector<IUpdatable*> updatables;

    auto ballRect = Rectangle(halfScreenWidht, halfScreenHeight, ballSize, ballSize);
    auto ball = Ball(ballRect, Vector2(1, 1), ballSpeed);
    rendables.push_back(&ball);
    updatables.push_back(&ball);

    auto leftRect = Rectangle(playerOnePos, halfScreenHeight, paddleWidth, paddleHeight);
    auto rightRect = Rectangle(playerTwoPos, halfScreenHeight, paddleWidth, paddleHeight);
    std::array<Paddle, 2> paddles
    {
        Paddle(leftRect, paddleSpeed),
        Paddle(rightRect, paddleSpeed)
    };

    auto pongGameManager = PongGameManager(&ball, maxScore, playerOneScoreTextPos,
        playerTwoScoreTextPos, infoTextPos, scoreFontSize, infoTextFontSize);
    auto inputHandler = InputHandler(&paddles[0], &paddles[1], &pongGameManager);

    updatables.push_back(&inputHandler);

    for (Paddle& paddle : paddles)
    {
        rendables.push_back(&paddle);
        updatables.push_back(&paddle);
    }

    updatables.push_back(&pongGameManager);
    rendables.push_back(&pongGameManager);

    while (!WindowShouldClose())
    {
        auto deltaTime = GetFrameTime();

        for (IUpdatable* updatable : updatables)
        {
            updatable->Update(deltaTime);
        }

        if (CheckCollisionRecs(paddles[0].GetRect(), ball.GetRect()))
        {
            ball.FlipMoveDir(BallMoveDirType::X);
            auto paddleRect = paddles[0].GetRect();
            auto ballRect = ball.GetRect();
            ball.SetPos(Vector2(paddleRect.x + paddleRect.width, ballRect.y));
        }

        if (CheckCollisionRecs(paddles[1].GetRect(), ball.GetRect()))
        {
            ball.FlipMoveDir(BallMoveDirType::X);
            auto paddleRect = paddles[1].GetRect();
            auto ballRect = ball.GetRect();
            ball.SetPos(Vector2(paddleRect.x - ballRect.width, ballRect.y));
        }

        BeginDrawing();
        ClearBackground(BLACK);
        for (IRendable* rendable : rendables)
        {
            rendable->Draw();
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}