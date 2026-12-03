#include "PongGameManager.h"
#include <string>

void PongGameManager::Update(float deltaTime)
{
	if (_ingameState == PongInGameState::Start || _ingameState == PongInGameState::WaitingForInput)
	{
		WaitingForInput();
	}
	else if (_ingameState == PongInGameState::Playing)
	{
		PlayGame();
	}
	else if (_ingameState == PongInGameState::Result)
	{
		Result();
	}
}

void PongGameManager::WaitingForInput()
{
	_ball->SetBallMoveState(BallMoveState::Freeze);

	if (_isStartButtonClicked)
	{
		_ingameState = PongInGameState::Playing;
		_isStartButtonClicked = false;
	}
}

void PongGameManager::PlayGame()
{
	_ball->SetBallMoveState(BallMoveState::Move);

	auto ballRect = _ball->GetRect();
	if (ballRect.x > _screenWidth)
	{
		_playerOneScore++;
		_ball->SetPos(Vector2(_screenWidth / 2, _screenHeight / 2));
		_ingameState = PongInGameState::WaitingForInput;
	}

	if (ballRect.x + ballRect.width < 0)
	{
		_playerTwoScore++;
		_ball->SetPos(Vector2(_screenWidth / 2, _screenHeight / 2));
		_ingameState = PongInGameState::WaitingForInput;
	}

	if (_playerOneScore >= _maxScore || _playerTwoScore >= _maxScore)
	{
		_ingameState = PongInGameState::Result;
	}
}

void PongGameManager::Result()
{
	_ball->SetBallMoveState(BallMoveState::Freeze);

	if (_isStartButtonClicked)
	{
		_playerOneScore = 0;
		_playerTwoScore = 0;
		_ingameState = PongInGameState::Playing;
		_isStartButtonClicked = false;
	}
}

void PongGameManager::Draw() const
{
	if (_ingameState == PongInGameState::Start)
	{
		std::string startText = "Press R to Start";
		int textWidth = MeasureText(startText.c_str(), _infoTextFontSize);
		int drawX = (_infoTextPos.x - textWidth / 2.0f);
		DrawText(startText.c_str(), drawX, _infoTextPos.y, _infoTextFontSize, WHITE);
	}
	else if (_ingameState == PongInGameState::Playing || _ingameState == PongInGameState::WaitingForInput)
	{
		std::string playerOneScoreText = std::to_string(_playerOneScore);
		int textWidth = MeasureText(playerOneScoreText.c_str(), _scoreFontSize);
		int drawX = (_playerOneScoreTextPos.x - textWidth / 2.0f);
		DrawText(playerOneScoreText.c_str(), drawX, _playerOneScoreTextPos.y, _scoreFontSize, WHITE);

		std::string playerTwoScoreText = std::to_string(_playerTwoScore);
		textWidth = MeasureText(playerTwoScoreText.c_str(), _scoreFontSize);
		drawX = (_playerTwoScoreTextPos.x - textWidth / 2.0f);
		DrawText(playerTwoScoreText.c_str(), drawX, _playerTwoScoreTextPos.y, _scoreFontSize, WHITE);
	}
	else if (_ingameState == PongInGameState::Result)
	{
		std::string winnerText = (_playerOneScore >= _maxScore)
			? "PLAYER 1 WINS"
			: "PLAYER 2 WINS";

		int textWidth = MeasureText(winnerText.c_str(), _infoTextFontSize);
		int drawX = (_infoTextPos.x - textWidth / 2.0f);
		DrawText(winnerText.c_str(), drawX, _infoTextPos.y, _infoTextFontSize, WHITE);
	}
	
}

void PongGameManager::SetStartFlag()
{
	if (_ingameState == PongInGameState::Playing)
	{
		return;
	}
	_isStartButtonClicked = true;
}