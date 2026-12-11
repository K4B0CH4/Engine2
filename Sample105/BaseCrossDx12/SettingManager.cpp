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
// 更新
	void SettingManager::Update()
	{
		// テスト用オブジェクトを生成済みなら何もしない
		if (m_TestObjectsCreated)
			return;

		auto& core = EngineCore::GetEngineCore();

		auto stage = core->GetActiveStage();

		// GameStage以外なら何もしない
		if (!std::dynamic_pointer_cast<GameStage>(stage))
			return;

		// Cubeを生成
		CreateObject(
			ObjectType::Cube,
			Vec3(2.0f, 0.5f, 0.0f)
		);

		// Sphereを生成
		CreateObject(
			ObjectType::Sphere,
			Vec3(-2.0f, 0.5f, 0.0f)
		);

		m_TestObjectsCreated = true;
	}
	// 破棄
	void SettingManager::Discard()
	{

	}

	std::shared_ptr<DefaultObject>
		SettingManager::CreateObject(
			ObjectType type,
			const Vec3& position)
	{
		auto& core = EngineCore::GetEngineCore();

		// アクティブなStageを取得
		auto stage =
			std::dynamic_pointer_cast<GameStage>(
				core->GetActiveStage()
			);

		if (!stage)
		{
			throw BaseException(
				L"アクティブなGameStageがありません",
				L"if (!stage)",
				L"SettingManager::CreateObject()"
			);
		}

		// オブジェクトを生成
		auto object = stage->AddGameObject<DefaultObject>();

		// 種類を設定
		switch (type)
		{
		case ObjectType::Cube:
			object->SetObjectMode(
				DefaultObject::ObjectMode::Cube
			);
			object->SetName(L"Cube");
			break;

		case ObjectType::Sphere:
			object->SetObjectMode(
				DefaultObject::ObjectMode::Sphere
			);
			object->SetName(L"Sphere");
			break;

		default:
		{
			throw BaseException(
				L"Unsupported object type",
				L"default",
				L"SettingManager::CreateObject()"
			);
		}
		}

		// 位置を設定
		object->SetPosition(position);

		return object;
	}

}
//end basecross
