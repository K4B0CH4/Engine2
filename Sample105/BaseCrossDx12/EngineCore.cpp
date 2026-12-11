/*!
@file EngineCore.cpp
@brief エンジンのコア機能の実装
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross
{
	std::unique_ptr<EngineCore, EngineCore::EngineCoreDeleter> EngineCore::m_EngineCore = nullptr;

	EngineCore::EngineCore():
	m_GameMode(GameMode::Place)
	{
	}

	// シングルトン構築
	std::unique_ptr<EngineCore, EngineCore::EngineCoreDeleter>& EngineCore::CreateEngineCore()
	{
		try
		{
			if (m_EngineCore.get() == 0)
			{
				// 自分自身の構築
				m_EngineCore.reset(new EngineCore());
				// 初期化
				m_EngineCore->Initialize();
			}
			return m_EngineCore;
		}
		catch (...)
		{
			throw;
		}
	}

	// シングルトン取得
	std::unique_ptr<EngineCore, EngineCore::EngineCoreDeleter>& EngineCore::GetEngineCore()
	{
		try
		{
			if (m_EngineCore.get() == 0)
			{
				throw BaseException
				(
					L"EngineCoreがまだ作成されてません",
					L"if (m_EngineCore.get() == 0)",
					L"EngineCore::GetEngineCore()"
				);
			}
			return m_EngineCore;
		}
		catch (...)
		{
			throw;
		}
	}


	// シングルトン破棄
	void EngineCore::DeleteEngineCore()
	{
		if (m_EngineCore.get())
		{
			// 削除処理
			m_EngineCore->Discard();
			// 自分自身の破棄
			m_EngineCore.reset();
		}
	}

	// 初期化
	void EngineCore::Initialize()
	{
		SettingManager::CreateSettingManager();
		//EditorManager::GetEditorManager();
		//SoundManager::CreateSoundManager();
	}

	// 更新
	void EngineCore::Update()
	{
		SettingManager::GetSettingManager()->Update();
		//EditorManager::GetEditorManager()->Update();

		//SoundManager::GetSoundManager()->Update();

	}

	// 破棄
	void EngineCore::Discard()
	{
		SettingManager::DeleteSettingManager();
		//EditorManager::DeleteEditorManager();
		//SoundManager::DeleteSoundManager();
	}


}
//end basecross
