#pragma once
// 開発中モード（戦闘中でも SPACE でタイトルに戻れる、など）
// Debug ビルドでは true、Release ビルドでは自動で false になる
// （Visual Studio は Debug ビルドのときだけ _DEBUG を定義する）
#ifdef _DEBUG
constexpr bool DEVELOP_MODE = true;
#else
constexpr bool DEVELOP_MODE = false;
#endif