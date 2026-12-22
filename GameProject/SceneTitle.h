#pragma once
#include "SceneBase.h"
#include "IntXY.h"
#include "FloatXY.h"

class SceneTitle : public SceneBase
{
	bool test;

	IntXY testPosI;
	FloatXY testPosF;

	float t = 1.5f;
	int t2 = 0;

	const float TES = 1.0f / 60.0f;

public:
	SceneTitle();
	~SceneTitle();

	SCENE_CLASS(SceneTitle)
};

