// =======================================
//  ライブラリ読込
// =======================================
#include "Game.h"
#include "DxLib.h"
#include "WindowSize.h"

// ------------------------------
// WinMain
// ------------------------------
int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_  HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd)
{

	// =======================================
	//  初期化処理
	// =======================================
	// ログの書き出しを無効化
	SetOutApplicationLogValidFlag(FALSE);	// ログの書き出しを無効化

	// ウィンドウモードの設定
	ChangeWindowMode(TRUE);					// ウインドウモードを有効化

	// ウィンドウサイズとカラービットの設定
	SetGraphMode(WINDOW_W, WINDOW_H, 32);

	// ウィンドウのタイトル
	SetMainWindowText("TD(仮)");

	// 背景色の設定
	SetBackgroundColor(128, 128, 128);

	// 垂直同期（VSync）を待たない
	// ゲームの速さを「1秒 = 60tick」に固定するため、待ち時間は Game.cpp で自分で管理する
	// （VSync を待つと、144Hz などのモニターで速さが変わってしまう）
	SetWaitVSyncFlag(FALSE);

	// ＤＸライブラリ初期化処理
	if (DxLib_Init() == -1)
	{
		return -1;							// エラーが起きたら直ちに終了
	}

	// ウィンドウ描画モード設定
	SetDrawScreen(DX_SCREEN_BACK);			// 裏画面に描画する


	// ゲームクラスのインスタンスを作成
	Game game_obj;

	// ゲームループを呼び出す
	game_obj.GameLoop();


	// =======================================
	//  終了処理
	// =======================================
	// ＤＸライブラリ使用の終了処理
	DxLib_End();							// ＤＸライブラリ使用の終了処理

	// ソフトの終了
	return 0;
}