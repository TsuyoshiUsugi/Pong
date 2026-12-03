#pragma once
#include "raylib.h"
#include "IRendable.h"
#include "IUpdatable.h"

enum class BallMoveDirType
{
	X,
	Y,
};

enum class BallMoveState
{
	Move,
	Freeze,
};

/// <summary>
/// Ç®å›Ç¢Ç…åÇÇøçáÇ§É{Å[Éã
/// </summary>
class Ball : public IRendable, public IUpdatable
{
public:
	Ball(Rectangle rect, Vector2 moveDir, float speed) : _rect(rect), _moveDir(moveDir), _speed(speed){ }
	void Update(float deltaTime) override;
	void Draw() const override;
	void FlipMoveDir(BallMoveDirType dirType);
	void SetPos(Vector2 pos);
	Rectangle GetRect() const { return _rect; }
	void SetBallMoveState(BallMoveState state);

private:
	Rectangle _rect;
	Vector2 _moveDir;
	float _speed;
	float _screenHeight = GetScreenHeight();
	bool _isFreezed = false;
	BallMoveState _ballMoveState = BallMoveState::Freeze;
};