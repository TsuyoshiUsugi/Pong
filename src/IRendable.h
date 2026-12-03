#pragma once

/// <summary>
/// インゲームで描画されるすべてのオブジェクトが継承する
/// </summary>
class IRendable
{
public:
	virtual void Draw() const = 0;
};

