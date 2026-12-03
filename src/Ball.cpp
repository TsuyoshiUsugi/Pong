#include "Ball.h"
#include "raymath.h"

void Ball::Update(float deltaTime)
{
	if (_ballMoveState == BallMoveState::Freeze)
	{
		return;
	}

	_rect.x += _moveDir.x * _speed * deltaTime;
	_rect.y += _moveDir.y * _speed * deltaTime;

	if (_rect.y < 0)
	{
		FlipMoveDir(BallMoveDirType::Y);
		_rect.y = 0;
	}
	else if (_rect.y + _rect.height > _screenHeight)
	{
		FlipMoveDir(BallMoveDirType::Y);
		_rect.y = _screenHeight - _rect.height;
	}
}

void Ball::FlipMoveDir(BallMoveDirType dirType)
{
	if (dirType == BallMoveDirType::X)
	{
		_moveDir.x *= -1;
	}
	else
	{
		_moveDir.y *= -1;
	}
}

void Ball::Draw() const
{
	DrawRectangleRec(_rect, WHITE);
}

void Ball::SetPos(Vector2 pos)
{
	_rect.x = pos.x;
	_rect.y = pos.y;
}

void Ball::SetBallMoveState(BallMoveState ballMoveState)
{
	_ballMoveState = ballMoveState;
}