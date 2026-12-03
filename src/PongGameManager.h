#pragma once
#include "raylib.h"
#include "IUpdatable.h"
#include "IRendable.h"
#include "Ball.h"

enum class PongInGameState
{
	Start,
	WaitingForInput,
	Playing,
	Result,
};

/// <summary>
/// ééçáÇÃä«óùÇÇ∑ÇÈÉNÉâÉX
/// </summary>
class PongGameManager : public IUpdatable, public IRendable
{
public:
	PongGameManager(Ball* ball, int maxScore, Vector2 playerOneScoreTextPos,
		Vector2 playerTwoScoreTextPos, Vector2 infoTextPos, int scoreFontSize, int infoTextFontSize)
		: _maxScore(maxScore), _ball(ball), _playerOneScoreTextPos(playerOneScoreTextPos),
		_playerTwoScoreTextPos(playerTwoScoreTextPos), _infoTextPos(infoTextPos),
		_scoreFontSize(scoreFontSize), _infoTextFontSize(infoTextFontSize) {}
	void Update(float deltaTime) override;
	void Draw() const override;
	
	void WaitingForInput();
	void PlayGame();
	void Result();
	void SetStartFlag();
private:
	int _playerOneScore = 0;
	int _playerTwoScore = 0;
	int _maxScore;
	Ball* _ball;
	float _screenWidth = GetScreenWidth();
	float _screenHeight = GetScreenHeight();

	Vector2 _playerOneScoreTextPos;
	Vector2 _playerTwoScoreTextPos;
	Vector2 _infoTextPos;
	int _scoreFontSize;
	int _infoTextFontSize;
	PongInGameState _ingameState = PongInGameState::Start;
	bool _isStartButtonClicked = false;
};