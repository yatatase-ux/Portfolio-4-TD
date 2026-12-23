#pragma once
#include "FloatXY.h"

struct TestUnitData
{

	int ID = 0;
	FloatXY wPos = { 0.0f, 0.0f };	// ワールド座標
	FloatXY size = { 0.0f, 0.0f };	// サイズ
	float moveSpeed = 0.0f;			// 移動速度：メートル／秒
	float ragne = 0.0f;				// 射程
};