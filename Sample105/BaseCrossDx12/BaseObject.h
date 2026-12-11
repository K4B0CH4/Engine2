/*!
@file BeseOblect.h
@brief ベースになるオブジェクト
*/

#pragma once
#include "stdafx.h"

namespace basecross
{
	class BeseObject : public GameObject
	{
	protected:
		std::wstring m_Name; // オブジェクトの名前

		std::shared_ptr<Transform> m_Transform; // トランスフォーム
		std::shared_ptr<Stage> m_Stage;

		Vec3 m_Position; // 位置
		Vec3 m_Rotation; // 回転
		Vec3 m_Scale;    // スケール

	public:
		BeseObject(const std::shared_ptr<Stage>& stage);
		~BeseObject();

		void OnCreate() override;
		void OnUpdate(double elapsedTime) override;


		void SetPosition(const Vec3& position);
		Vec3 GetPosition() const;


		void SetRotation(const Vec3& rotation);
		Vec3 GetRotation() const;

		void SetScale(const Vec3& scale);
		Vec3 GetScale() const;


		void SetName(const std::wstring& name);
		const std::wstring& GetName();
	};

}
//end basecross
