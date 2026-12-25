#pragma once

class Unit
{
	bool  active = false;		// この枠が使われているか
	float x = 0.0f;				// ワールド座標（メートル）。キャラの中心
	float speedPerTick = 0.0f;	// 1tick に進む距離（メートル）。出撃時に「秒あたり」から変換済み
	float range = 0.0f;			// 射程（メートル）
	float halfWidth = 0.5f;		// 体の幅の半分（メートル）。1-A では全員同じ値で固定

public:

};

