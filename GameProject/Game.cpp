#include "Game.h"
#include "DxLib.h"
#include <ctime>
#include "SceneTitle.h"
#include "Tick.h"

Game::Game()
{
	SM = std::make_unique<SceneManager>(std::make_unique<SceneTitle>());
}

Game::~Game()
{

}

/// <summary>
/// ゲームループ
/// </summary>
void Game::GameLoop()
{

	// =======================================
	//  初期化処理
	// =======================================

	// 1秒のマイクロ秒数（GetNowHiPerformanceCount はマイクロ秒で時刻を返す）
	const LONGLONG MICRO_PER_SECOND = 1000000;

	// 1フレームの長さ（マイクロ秒）。遅れの判定に使う
	const LONGLONG FRAME_TIME = MICRO_PER_SECOND / TICK_PER_SECOND;

	// 待ち時間の基準
	// 1/60 秒は割り切れない（16666.66…マイクロ秒）ので、
	// 「基準の時刻 ＋ フレーム数 × 1/60 秒」で毎回目標の時刻を計算して、誤差が積み重ならないようにする
	LONGLONG baseTime = GetNowHiPerformanceCount();
	LONGLONG frameCount = 0;

	// ------------------------------
	//  ゲームループ
	// ------------------------------
	while (ProcessMessage() == 0)
	{
		// リフレッシュレートを設定するための処理
		clock_t check_fps = clock() + CLOCKS_PER_SEC / 60;

		// マウスカーソル表示設定
		SetMouseDispFlag(TRUE);

		// 画面上の描画を初期化（画面を消去）
		ClearDrawScreen();

		// =======================================
		//  更新・描画処理
		// =======================================
		SM->Update();

		// =======================================
		//  次のフレームの時刻まで待つ
		// =======================================
		++frameCount;
		const LONGLONG targetTime = baseTime + frameCount * MICRO_PER_SECOND / TICK_PER_SECOND;

		const LONGLONG now = GetNowHiPerformanceCount();
		if (now > targetTime + FRAME_TIME)
		{
			// 処理が重くて1フレーム以上遅れた場合は、遅れを取り戻そうとせず、基準を今に置き直す
			// （取り戻そうとすると、待ち時間なしで何フレームも連続で進んで早送りのようになるため）
			baseTime = now;
			frameCount = 0;
		}
		else
		{
			// 目標の時刻になるまで待つ
			while (GetNowHiPerformanceCount() < targetTime) {}
		}

		// 裏画面の描画を表に反映
		ScreenFlip();

		// ESCキーでループから抜ける
		if (CheckHitKey(KEY_INPUT_ESCAPE)) {
			break;
		}

	}
}