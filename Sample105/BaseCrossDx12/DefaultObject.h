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
		// デフォルト形状はCubeにする
		ObjectMode m_ObjectMode = ObjectMode::Cube;

		// 現在のObjectModeに対応するメッシュを設定する
		void ApplyObjectMode();

	public:
		DefaultObject(const std::shared_ptr<Stage>& stage);
		~DefaultObject();

		void OnCreate() override;

		ObjectMode GetObjectMode() const
		{
			return m_ObjectMode;
		}

		void SetObjectMode(ObjectMode mode);
	};
}
//end basecross
