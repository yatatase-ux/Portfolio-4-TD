#pragma once

// ====================================================================
// 拠点
//
// ・ワールド座標の位置と HP を持つ
// ・HP が 0 以下になったら破壊（＝そのチームの負け）
// ====================================================================
class Tower
{
	float x = 0.0f;			// ワールド座標（メートル）。拠点の中心
	float halfWidth = 2.0f;	// 拠点の幅の半分（メートル）
	int   hp = 0;			// 今の HP
	int   maxHp = 0;		// 最大 HP

public:
	// 位置と HP を決める
	void Init(float towerX, int towerHp)
	{
		x = towerX;
		hp = towerHp;
		maxHp = towerHp;
	}

	// ダメージを受ける。HP は 0 より下にはしない
	void TakeDamage(int damage)
	{
		hp -= damage;
		if (hp < 0) hp = 0;
	}

	// 破壊されたか
	bool IsDestroyed() const { return hp <= 0; }

	// 「相手を向いている側の端」のワールド座標
	// dir：このチームが歩く向き（+1：右へ、-1：左へ）
	float GetFrontX(int dir) const { return x + halfWidth * dir; }

	// ---- 読み取り用 ----
	float GetX() const { return x; }
	float GetHalfWidth() const { return halfWidth; }
	int   GetHp() const { return hp; }
	int   GetMaxHp() const { return maxHp; }
};