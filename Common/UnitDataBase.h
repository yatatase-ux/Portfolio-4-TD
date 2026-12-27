#pragma once
#include "UnitData.h"
#include <string>
#include <vector>

// ====================================================================
// ユニットの設計図の一覧
//
// ・CSV ファイルを読み込んで、UnitData の一覧として持つ
// ・DxLib は使わない（ツールのプロジェクトでも同じものを使えるように）
// ・戦闘中に増えたり減ったりはしない。最初に1回読み込むだけ
// ====================================================================
class UnitDataBase
{
	std::vector<UnitData> list;	// 読み込んだ設計図。CSV の行の順に並ぶ
	std::string errorMessage;	// 読み込みに失敗したときの理由

public:
	// CSV ファイルを読み込む。前に読み込んだ内容は消える
	// 戻り値：成功したら true。失敗したら false（理由は GetErrorMessage() で読む）
	bool Load(const std::string& path);

	// id で設計図を探す
	// 戻り値：見つかったらその設計図を指すポインタ、見つからなければ nullptr
	// （ポインタが使えるのは、次に Load するまで。Load すると中身が作り直されるため）
	const UnitData* Find(int id) const;

	// ---- 読み取り用 ----
	int GetCount() const { return (int)list.size(); }
	const UnitData& Get(int index) const { return list[index]; }
	const std::string& GetErrorMessage() const { return errorMessage; }
};