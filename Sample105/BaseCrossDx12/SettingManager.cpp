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
		// オブジェクト生成は、エディタ操作からAddDefaultObject()を呼び出して行う。
		// 毎フレーム生成しないよう、ここでは生成処理を行わない。
	}

	// DefaultObject（Cube）を追加
	std::shared_ptr<DefaultObject> SettingManager::AddDefaultObject(const Vec3& position)
	{
		// 現在のアクティブStageを取得
		auto& core = EngineCore::GetEngineCore();
		auto stage = std::dynamic_pointer_cast<GameStage>(core->GetActiveStage());

		// GameStageが存在しない場合は生成できない
		if (!stage)
		{
			throw BaseException
			(
				L"アクティブなGameStageがありません",
				L"if (!stage)",
				L"SettingManager::AddDefaultObject()"
			);
		}

		// Stageにオブジェクトを追加
		auto object = stage->AddGameObject<DefaultObject>();
		object->SetPosition(position);
		object->SetName(L"Cube");

		return object;
	}

	// 破棄
	void SettingManager::Discard()
	{
	}

}
//end basecross
