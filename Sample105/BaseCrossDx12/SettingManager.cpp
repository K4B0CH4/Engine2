/*!
@file SettingManager.cpp
@brief 配置マネージャーの実装
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross
{

	std::unique_ptr<SettingManager, SettingManager::SettingManagerDeleter> SettingManager::m_SettingManagerDeleter = nullptr;

	SettingManager::SettingManager()
	{
	}

	// シングルトン構築
	std::unique_ptr<SettingManager, SettingManager::SettingManagerDeleter>& SettingManager::CreateSettingManager()
	{
		try
		{
			if (m_SettingManagerDeleter.get() == 0)
			{
				// 自分自身の構築
				m_SettingManagerDeleter.reset(new SettingManager());
				// 初期化
				m_SettingManagerDeleter->Initialize();
			}
			return m_SettingManagerDeleter;
		}
		catch (...)
		{
			throw;
		}
	}

	// シングルトン取得
	std::unique_ptr<SettingManager, SettingManager::SettingManagerDeleter>& SettingManager::GetSettingManager()
	{
		try
		{
			if (m_SettingManagerDeleter.get() == 0)
			{
				throw BaseException
				(
					L"SettingManagerがまだ作成されてません",
					L"if (m_SettingManagerDeleter.get() == 0)",
					L"SettingManager::GetSettingManager()"
				);
			}
			return m_SettingManagerDeleter;
		}
		catch (...)
		{
			throw;
		}
	}


	// シングルトン破棄
	void SettingManager::DeleteSettingManager()
	{
		if (m_SettingManagerDeleter.get())
		{
			// 削除処理
			m_SettingManagerDeleter->Discard();
			// 自分自身の破棄
			m_SettingManagerDeleter.reset();
		}
	}

	// 初期化
	void SettingManager::Initialize()
	{
		
	}

	// 更新
	void SettingManager::Update()
	{
		auto& core = EngineCore::GetEngineCore();
		//auto scene = core->GetScene<Scene>();
		auto stage = core->GetActiveStage();

		if (std::dynamic_pointer_cast<GameStage>(stage) == nullptr) return;

		auto obj = stage->AddGameObject<DefaultObject>();

		obj->SetObjectMode(DefaultObject::ObjectMode::Sphere);


	}

	// 破棄
	void SettingManager::Discard()
	{

	}

}
//end basecross
