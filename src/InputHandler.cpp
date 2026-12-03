#include "InputHandler.h"

void InputHandler::Update(float deltaTime)
{
	HandleInput(*_paddleOne, IsKeyDown(KEY_W), IsKeyDown(KEY_S));
	HandleInput(*_paddleTwo, IsKeyDown(KEY_UP), IsKeyDown(KEY_DOWN));

	if (IsKeyPressed(KEY_R))
	{
		_pongGameManager->SetStartFlag();
	}
}

void InputHandler::HandleInput(Paddle& paddle, bool up, bool down)
{
	if (up && down)
	{
		paddle.SetInputDir((PaddleInputDir::None));
	}
	else if (up)
	{
		paddle.SetInputDir((PaddleInputDir::Up));
	}
	else if (down)
	{
		paddle.SetInputDir((PaddleInputDir::Down));
	}
	else
	{
		paddle.SetInputDir((PaddleInputDir::None));
	}
}