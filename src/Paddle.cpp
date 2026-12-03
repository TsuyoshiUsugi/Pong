#include "Paddle.h"

void Paddle::SetInputDir(PaddleInputDir inputDir)
{
	_inputDir = inputDir;
}

void Paddle::Update(float deltaTime)
{
	if (_inputDir == PaddleInputDir::Up)
	{
		_rect.y += -_speed * deltaTime;
	}
	else if (_inputDir == PaddleInputDir::Down)
	{
		_rect.y += _speed * deltaTime;
	}

	if (_rect.y < 0)
	{
		_rect.y = 0;
	}

	if (_rect.y + _rect.height > _screenHeight)
	{
		_rect.y = _screenHeight - _rect.height;
	}

}

void Paddle::Draw() const
{
	DrawRectangleRec(_rect, WHITE);
}

