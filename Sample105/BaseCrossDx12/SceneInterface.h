/*!
@file SceneInterface.h
@brief シーンインターフェース
*/
#pragma once
#include "stdafx.h"
#include "ShapeInterface.h"

namespace basecross 
{
	class SceneInterface :public ObjectInterface, public ShapeInterface
	{
	protected:
		SceneInterface() {};
		virtual ~SceneInterface() {};
	};
}