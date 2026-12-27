#pragma once
#include "SceneBase.h"
#include "Stage.h"
#include "UnitDataBase.h"

class SceneInGame : public SceneBase
{
	Stage stage;						// 1ステージ分の戦闘（戦場・魂など）。描画のことは知らない
	float worldOriginScreenX = 100.0f;	// ワールドの原点（x = 0）が画面のどこに来るか（ピクセル）

	UnitDataBase unitDatabase;			// ユニットの設計図の一覧（CSV から読み込む）
	bool unitDataLoaded = false;		// 読み込みに成功したか

	int tickCount = 0;					// 確認用：シーンに入ってから何 tick たったか
	int enterTimeMs = 0;				// 確認用：シーンに入った時刻（ミリ秒）

public:

	SceneInGame();
	~SceneInGame();

	SCENE_CLASS(SceneInGame)
};