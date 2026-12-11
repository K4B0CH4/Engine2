#pragma once
#include "stdafx.h"

namespace basecross
{
	class Hierarchy
	{
	public:
		// Hierarchyに表示する項目
		struct Item
		{
			std::shared_ptr<GameObject> object;
			std::wstring name;
		};

	private:
		// オブジェクト一覧
		std::vector<Item> m_Items;

		// 選択中のオブジェクト
		std::weak_ptr<GameObject> m_SelectedObject;

	public:
		// Stageからオブジェクト一覧を取得
		void Refresh();

		// オブジェクト一覧を取得
		const std::vector<Item>& GetItems() const;

		// オブジェクトを選択
		void SetSelectedObject(
			const std::shared_ptr<GameObject>& object
		);

		// 選択中のオブジェクトを取得
		std::shared_ptr<GameObject> GetSelectedObject() const;
	};
}