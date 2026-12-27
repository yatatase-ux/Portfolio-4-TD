#include "UnitDataBase.h"
#include <fstream>	// std::ifstream（ファイルを読む）
#include <sstream>	// std::stringstream（文字列を区切る）

namespace
{
	// CSV の列の並び（左から 0, 1, 2, …）
	// 列の順番を変えたくなったら、ここを並べ替えるだけで済む
	enum Column
	{
		COL_ID,
		COL_NAME,
		COL_HP,
		COL_ATTACK,
		COL_ATTACK_INTERVAL,
		COL_RANGE,
		COL_MOVE_SPEED,

		COL_NUM		// 列の数
	};

	// 1行の文字列を、区切り文字で分けて返す
	// 例："1,ゴブリン,150" → { "1", "ゴブリン", "150" }
	std::vector<std::string> Split(const std::string& line, char delimiter)
	{
		std::vector<std::string> cells;
		std::stringstream ss(line);
		std::string cell;

		// getline の第3引数に区切り文字を渡すと、改行ではなくその文字ごとに切り出せる
		while (std::getline(ss, cell, delimiter))
		{
			cells.push_back(cell);
		}
		return cells;
	}
}

bool UnitDataBase::Load(const std::string& path)
{
	list.clear();
	errorMessage.clear();

	std::ifstream file(path);
	if (!file)
	{
		errorMessage = path + " が開けません";
		return false;
	}

	std::string line;
	int lineNumber = 0;	// 今読んでいるのが何行目か（エラーの表示に使う）

	while (std::getline(file, line))
	{
		++lineNumber;

		// 1行目は列の名前（見出し）なので飛ばす
		if (lineNumber == 1) continue;

		// 行の最後に '\r' が残っていたら取り除く
		// （改行コードが CRLF のファイルを、Windows 以外の方法で読んだときに残ることがある）
		if (!line.empty() && line.back() == '\r') line.pop_back();

		// 空行は飛ばす（ファイルの最後に空行があっても失敗しないように）
		if (line.empty()) continue;

		const std::vector<std::string> cells = Split(line, ',');
		if ((int)cells.size() < COL_NUM)
		{
			errorMessage = std::to_string(lineNumber) + "行目：列が足りません";
			return false;
		}

		UnitData data;
		try
		{
			// std::stoi：文字列 → int、std::stof：文字列 → float
			// 数字として読めない文字列（空欄など）だと、例外を投げる
			data.id = std::stoi(cells[COL_ID]);
			data.name = cells[COL_NAME];
			data.hp = std::stoi(cells[COL_HP]);
			data.attack = std::stoi(cells[COL_ATTACK]);
			data.attackInterval = std::stof(cells[COL_ATTACK_INTERVAL]);
			data.range = std::stof(cells[COL_RANGE]);
			data.moveSpeed = std::stof(cells[COL_MOVE_SPEED]);
		}
		catch (const std::exception&)
		{
			errorMessage = std::to_string(lineNumber) + "行目：数値として読めない値があります";
			return false;
		}

		// ID は 0 以上にする（-1 は「まだ値が入っていない」の意味で使うため）
		if (data.id < 0)
		{
			errorMessage = std::to_string(lineNumber) + "行目：ID は 0 以上にしてください";
			return false;
		}
		// 同じ ID がすでにあったら失敗にする
		// （重複していると、Find がどちらを返すか分からなくなるため）
		if (Find(data.id) != nullptr)
		{
			errorMessage = std::to_string(lineNumber) + "行目：ID " + std::to_string(data.id) + " が重複しています";
			return false;
		}

		list.push_back(data);
	}

	return true;
}

const UnitData* UnitDataBase::Find(int id) const
{
	// 先頭から順に、id が一致するものを探す
	// 設計図の数は多くても数十～数百なので、順番に探すだけで十分速い
	for (const UnitData& data : list)
	{
		if (data.id == id) return &data;
	}
	return nullptr;
}