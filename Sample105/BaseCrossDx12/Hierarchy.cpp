#include "stdafx.h"
#include "Project.h"

namespace basecross
{
	// オブジェクト一覧を更新
	void Hierarchy::Refresh()
	{
		// 一度一覧をクリア
		m_Items.clear();

		// EngineCoreを取得
		auto& core = EngineCore::GetEngineCore();

		// アクティブなStageを取得
		auto stage = core->GetActiveStage();

		// Stageが存在しない場合
		if (!stage)
		{
			m_SelectedObject.reset();
			return;
		}

		// Stage内のGameObject一覧を取得
		const auto& objects = stage->GetGameObjectVec();

		size_t index = 0;

		for (const auto& object : objects)
		{
			if (!object)
			{
				continue;
			}

			std::wstring objectName;

			// BeseObjectなら登録されている名前を取得
			auto baseObject =
				std::dynamic_pointer_cast<BeseObject>(object);

			if (baseObject)
			{
				objectName = baseObject->GetName();
			}

			// 名前が設定されていない場合
			// またはBeseObject以外の場合
			if (objectName.empty())
			{
				objectName =
					L"GameObject_" + std::to_wstring(index);
			}

			// 一覧に追加
			Item item;
			item.object = object;
			item.name = objectName;

			m_Items.push_back(item);

			index++;
		}

		// 選択中のオブジェクトがまだStageに存在するか確認
		auto selected = m_SelectedObject.lock();

		if (selected)
		{
			bool found = false;

			for (const auto& item : m_Items)
			{
				if (item.object == selected)
				{
					found = true;
					break;
				}
			}

			if (!found)
			{
				m_SelectedObject.reset();
			}
		}
	}

	// オブジェクト一覧を取得
	const std::vector<Hierarchy::Item>& Hierarchy::GetItems() const
	{
		return m_Items;
	}

	// オブジェクトを選択
	void Hierarchy::SetSelectedObject(
		const std::shared_ptr<GameObject>& object)
	{
		if (!object)
		{
			m_SelectedObject.reset();
			return;
		}

		// Hierarchy内に存在するオブジェクトだけ選択する
		for (const auto& item : m_Items)
		{
			if (item.object == object)
			{
				m_SelectedObject = object;
				return;
			}
		}

		m_SelectedObject.reset();
	}

	// 選択中のオブジェクトを取得
	std::shared_ptr<GameObject> Hierarchy::GetSelectedObject() const
	{
		return m_SelectedObject.lock();
	}
}