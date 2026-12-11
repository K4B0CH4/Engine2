#include "stdafx.h"
#include "Project.h"

namespace basecross
{
	// シングルトン実体
	EditorManager::EditorManagerPtr
		EditorManager::m_EditorManager = nullptr;

	// コンストラクタ
	EditorManager::EditorManager()
		: m_ToolMode(ToolMode::Select)
	{}

	// 作成
	EditorManager::EditorManagerPtr&
		EditorManager::CreateEditorManager()
	{
		if (m_EditorManager == nullptr)
		{
			m_EditorManager.reset(new EditorManager());
			m_EditorManager->Initialize();
		}

		return m_EditorManager;
	}

	// 取得
	EditorManager::EditorManagerPtr&
		EditorManager::GetEditorManager()
	{
		if (m_EditorManager == nullptr)
		{
			throw BaseException(
				L"EditorManagerがまだ作成されていません",
				L"m_EditorManager == nullptr",
				L"EditorManager::GetEditorManager()"
			);
		}

		return m_EditorManager;
	}

	// 削除
	void EditorManager::DeleteEditorManager()
	{
		if (m_EditorManager != nullptr)
		{
			m_EditorManager->Discard();
			m_EditorManager.reset();
		}
	}

	// 初期化
	void EditorManager::Initialize()
	{
		m_ToolMode = ToolMode::Select;
	}

	// 更新
	void EditorManager::Update()
	{
		m_Hierarchy.Refresh();
	}

	// 破棄
	void EditorManager::Discard()
	{}

	// 操作モード設定
	void EditorManager::SetToolMode(ToolMode mode)
	{
		m_ToolMode = mode;
	}

	// 操作モード取得
	EditorManager::ToolMode EditorManager::GetToolMode() const
	{
		return m_ToolMode;
	}

	// Hierarchy取得
	Hierarchy& EditorManager::GetHierarchy()
	{
		return m_Hierarchy;
	}
}