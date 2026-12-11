/*!
@file DefaultObject.cpp
@brief defaultオブジェクトの実装
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross
{
	DefaultObject::DefaultObject(const std::shared_ptr<Stage>& stage) :
		BeseObject(stage)
	{
	}

	DefaultObject::~DefaultObject()
	{
	}

	void DefaultObject::OnCreate()
	{
		// 基底クラスでTransformの取得と初期化を行う
		BeseObject::OnCreate();

		// 描画コンポーネントを作成して形状を設定する
		m_draw = AddComponent<BcPNTStaticDraw>();
		ApplyObjectMode();
	}

	void DefaultObject::ApplyObjectMode()
	{
		if (!m_draw)
		{
			return;
		}

		switch (m_ObjectMode)
		{
		case ObjectMode::Cube:
			m_draw->SetBaseMesh(L"DEFAULT_CUBE");
			break;

		case ObjectMode::Sphere:
			m_draw->SetBaseMesh(L"DEFAULT_SPHERE");
			break;
		}
	}

	void DefaultObject::SetObjectMode(ObjectMode mode)
	{
		m_ObjectMode = mode;
		ApplyObjectMode();
	}
}
//end basecross
