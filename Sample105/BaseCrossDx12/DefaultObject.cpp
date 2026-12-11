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
		m_Transform = GetComponent<Transform>();
		m_Transform->SetPosition(m_Position);
		m_Transform->SetRotation(m_Rotation);
		m_Transform->SetScale(m_Scale);

		m_draw = AddComponent<BcPNTStaticDraw>();



	}

	void DefaultObject::OnUpdate(double elapsedTime)
	{
		// Update logic can be added here if needed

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

}
//end basecross

