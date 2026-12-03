#pragma once
#include "IRendable.h"
#include "IUpdatable.h"
#include "raylib.h"

enum class PaddleInputDir
{
	None,
	Up,
	Down,
};

/// <summary>
/// ゲームで使うボールをはじくパドル
/// </summary>
class Paddle : public IRendable, public IUpdatable
{
public:
	Paddle(Rectangle rect, float speed) : _rect(rect), _speed(speed) { }
	void SetInputDir(PaddleInputDir inputDir);
	void Update(float deltaTime) override;
	void Draw() const override;
	Rectangle GetRect() const { return _rect; }

private:
	Rectangle _rect;
	float _speed;
	PaddleInputDir _inputDir = PaddleInputDir::None;
	float _screenHeight = GetScreenHeight();
};