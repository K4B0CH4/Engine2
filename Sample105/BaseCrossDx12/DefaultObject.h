/*!
@file DefaultObject.h
@brief defaultオブジェクト
*/

#pragma once
#include "stdafx.h"

namespace basecross 
{
	class DefaultObject : public BeseObject
	{
	private:
		std::shared_ptr<BcPNTStaticDraw> m_draw; // ドローコンポーネント


	public:
		enum class ObjectMode
		{
			Cube,
			Sphere,
		};

	private:
		ObjectMode m_ObjectMode;
	public:
		DefaultObject(const std::shared_ptr<Stage>& stage);
		~DefaultObject();

		void OnCreate() override; 
		void OnUpdate(double elapsedTime) override;

	ObjectMode DefaultObject::GetObjectMode() const
	{
		return m_ObjectMode;
	}

	void DefaultObject::SetObjectMode(ObjectMode mode)
	{
		m_ObjectMode = mode;
	}

	};

}
//end basecross
