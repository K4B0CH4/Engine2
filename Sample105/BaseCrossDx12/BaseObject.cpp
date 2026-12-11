/*!
@file DefaultObject.cpp
@brief defaultオブジェクトの実装
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross
{
	BeseObject::BeseObject(const std::shared_ptr<Stage>& stage) :
		GameObject(stage),
		m_Position(0, 0, 0),
		m_Rotation(0, 0, 0),
		m_Scale(1, 1, 1)
	{}

	BeseObject::~BeseObject()
	{}

	void BeseObject::OnCreate()
	{
		m_Transform = GetComponent<Transform>();
		m_Transform->SetPosition(m_Position);
		m_Transform->SetRotation(m_Rotation);
		m_Transform->SetScale(m_Scale);

	}

	void BeseObject::OnUpdate(double elapsedTime)
	{

	}

	void BeseObject::SetPosition(const Vec3& position)
	{
		m_Position = position;
		if (m_Transform)
		{
			m_Transform->SetPosition(position);
		}
	}

	Vec3 BeseObject::GetPosition() const
	{
		return m_Position;
	}

	void BeseObject::SetRotation(const Vec3& rotation)
	{
		m_Rotation = rotation;
		if (m_Transform)
		{
			m_Transform->SetRotation(rotation);
		}
	}

	Vec3 BeseObject::GetRotation() const
	{
		return m_Rotation;
	}


	void BeseObject::SetScale(const Vec3& scale)
	{
		m_Scale = scale;
		if (m_Transform)
		{
			m_Transform->SetScale(scale);
		}
	}

	Vec3 BeseObject::GetScale() const
	{
		return m_Scale;
	}

	void BeseObject::SetName(const std::wstring& name)
	{
		m_Name = name;
	}

	const std::wstring& BeseObject::GetName()
	{
		return m_Name;
	}
}
//end basecross

