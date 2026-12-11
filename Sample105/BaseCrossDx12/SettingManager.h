/*!
@file SettingManager.h
@brief 配置マネージャー
*/

#pragma once
#include "stdafx.h"


namespace basecross{

	class DefaultObject;

	class SettingManager
	{
	private:
		struct SettingManagerDeleter
		{
			void operator()(SettingManager* p) { delete p; }
		};
		static std::unique_ptr<SettingManager, SettingManagerDeleter> m_SettingManagerDeleter;

		SettingManager();
		virtual ~SettingManager() {}

		std::shared_ptr<GameObject> m_Player;

		bool m_TestObjectsCreated = false;
	public:

		// オブジェクトの種類
		enum class ObjectType
		{
			Cube,
			Sphere
		};

		// オブジェクト生成
		std::shared_ptr<DefaultObject> CreateObject(
			ObjectType type,
			const Vec3& position
		);

		/*!
		@brief	配置マネージャーを作成
		@return なし
		*/
		static std::unique_ptr<SettingManager, SettingManagerDeleter>& CreateSettingManager();

		/*!
		@brief 配置マネージャーを取得
		@return配置マネージャー
		*/
		static std::unique_ptr<SettingManager, SettingManagerDeleter>& GetSettingManager();

		/*!
		@brief 配置マネージャーを削除
		@return なし
		*/
		static void DeleteSettingManager();

		/*!
		@brief 配置マネージャーを初期化
		@return なし
		*/
		void Initialize();

		/*!
		@brief 配置マネージャーを更新
		@return なし
		*/
		void Update();

		/*!
		@brief 配置マネージャーを破棄
		@return なし
		*/
		void Discard();



	private:
		//コピー禁止
		SettingManager(const SettingManager&) = delete;
		SettingManager& operator=(const SettingManager&) = delete;
		//ムーブ禁止
		SettingManager(const SettingManager&&) = delete;
		SettingManager& operator=(const SettingManager&&) = delete;
	};

}
//end basecross
