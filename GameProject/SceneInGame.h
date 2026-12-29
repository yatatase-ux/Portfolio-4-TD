#pragma once
#include "SceneBase.h"
#include "Stage.h"
#include "StageView.h"
#include "StageController.h"
#include "UnitDataBase.h"

class SceneInGame : public SceneBase
{
	Stage           stage;			// Model：1ステージ分の戦闘（戦場・魂・出撃枠）
	StageView       view;			// View：stage を読んで描く
	StageController controller;		// Controller：キー入力を stage への命令に変える

	UnitDataBase unitDatabase;		// ユニットの設計図の一覧（CSV から読み込む）
	bool unitDataLoaded = false;	// 読み込みに成功したか

	int nowGameTime = 0;

public:
	SceneInGame();
	~SceneInGame();

	SCENE_CLASS(SceneInGame)
};