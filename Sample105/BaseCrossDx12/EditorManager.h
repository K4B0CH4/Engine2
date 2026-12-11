#pragma once
#include "stdafx.h"
#include "Hierarchy.h"

namespace basecross
{
	class EditorManager
	{
	public:
		// 操作モード
		enum class ToolMode
		{
			Select,
			Move,
			Rotate,
			Scale
		};

		// シングルトン用デリーター
		struct EditorManagerDeleter
		{
			void operator()(EditorManager* p)
			{
				delete p;
			}
		};

		// ポインタ型
		using EditorManagerPtr =
			std::unique_ptr<EditorManager, EditorManagerDeleter>;

	private:
		// シングルトン
		static EditorManagerPtr m_EditorManager;

		// コンストラクタ
		EditorManager();

		// デストラクタ
		virtual ~EditorManager() {}

		// 現在の操作モード
		ToolMode m_ToolMode;

		// Hierarchy
		Hierarchy m_Hierarchy;

	public:
		// 作成
		static EditorManagerPtr& CreateEditorManager();

		// 取得
		static EditorManagerPtr& GetEditorManager();

		// 削除
		static void DeleteEditorManager();

		// 初期化
		void Initialize();

		// 更新
		void Update();

		// 破棄
		void Discard();

		// 操作モード設定
		void SetToolMode(ToolMode mode);

		// 操作モード取得
		ToolMode GetToolMode() const;

		// Hierarchy取得
		Hierarchy& GetHierarchy();

	private:
		// コピー禁止
		EditorManager(const EditorManager&) = delete;
		EditorManager& operator=(const EditorManager&) = delete;

		// ムーブ禁止
		EditorManager(EditorManager&&) = delete;
		EditorManager& operator=(EditorManager&&) = delete;
	};
}