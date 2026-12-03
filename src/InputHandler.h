#pragma once
#include <vector>
#include "Paddle.h"
#include "IUpdatable.h"
#include "PongGameManager.h"

/// <summary>
/// ゲーム全体の入力を管理するクラス
/// </summary>
class InputHandler : public IUpdatable
{
public:
	InputHandler(Paddle* paddleOne, Paddle* paddleTwo, PongGameManager* pongGameManager) : _paddleOne(paddleOne), _paddleTwo(paddleTwo), _pongGameManager(pongGameManager){}
	void Update(float deltaTime) override;

private:
	Paddle* _paddleOne;
	Paddle* _paddleTwo;
	PongGameManager* _pongGameManager;
	void HandleInput(Paddle& paddle, bool up, bool down);
};