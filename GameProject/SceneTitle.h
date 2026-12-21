#pragma once
#include "SceneBase.h"
#include "IntXY.h"
#include "FloatXY.h"

class SceneTitle : public SceneBase
{
	bool test;

	IntXY testPosI;
	FloatXY testPosF;

public:
	SceneTitle();
	~SceneTitle();

	SCENE_CLASS(SceneTitle)
};

