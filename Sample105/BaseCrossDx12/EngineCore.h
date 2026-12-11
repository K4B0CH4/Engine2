/*!
@file EngineCore.h
@brief エンジンのコア機能
*/

#pragma once
#include "stdafx.h"

namespace basecross {
	class SceneInterface;

	class EngineCore
	{
	public:
		// 配置モード / プレイモード
		enum class GameMode
		{
			Place,
			Play,
		};

	private:
		struct EngineCoreDeleter
		{
			void operator()(EngineCore* p) { delete p; }
		};

		static std::unique_ptr<EngineCore, EngineCoreDeleter> m_EngineCore;
		std::shared_ptr<SceneInterface> m_SceneInterface; ///< シーン
		std::weak_ptr<Stage> m_ActiveStage;
		GameMode m_GameMode;

		EngineCore();
		virtual ~EngineCore() {}

	public:
		/*!
		@brief エンジンコアを作成
		@return エンジンコア
		*/
		static std::unique_ptr<EngineCore, EngineCoreDeleter>& CreateEngineCore();

		/*!
		@brief エンジンコアを取得
		@return エンジンコア
		*/
		static std::unique_ptr<EngineCore, EngineCoreDeleter>& GetEngineCore();

		/*!
		@brief エンジンコアを削除
		@return なし
		*/
		static void DeleteEngineCore();

		/*!
		@brief エンジンコアを初期化
		@return なし
		*/
		void Initialize();

		/*!
		@brief エンジンコアを更新
		@return なし
		*/
		void Update();

		/*!
		@brief エンジンコアを破棄
		@return なし
		*/
		void Discard();

		/*!
		@brief ゲームモードを設定
		@param mode 設定するゲームモード
		@return なし
		*/
		void SetGameMode(GameMode mode)
		{
			m_GameMode = mode;
		}

		/*!
		@brief ゲームモードを取得
		@return 現在のゲームモード
		*/
		GameMode GetGameMode() const
		{
			return m_GameMode;
		}

		/*!
		@brief シーンの取得
		@tparam T シーンクラス
		@return シーン
		*/
		template<typename T>
		std::shared_ptr<T> GetScene() const
		{
			auto ptr = std::dynamic_pointer_cast<T>(m_SceneInterface);
			if (!ptr)
			{
				std::wstring message = L"m_SceneInterfaceを";
				message += Util::GetWSTypeName<T>();
				message += L"型のシーンに型変換できません";
				throw BaseException(
					message,
					L"if(!dynamic_pointer_cast<T>(m_SceneInterface))",
					L"EngineCore::GetScene<T>()"
				);
			}
			return ptr;
		}

		/*!
		@brief アクティブなStageを設定
		@param stage 設定するStage
		*/
		void SetActiveStage(const std::shared_ptr<Stage>& stage)
		{
			m_ActiveStage = stage;
		}

		/*!
		@brief アクティブなStageを取得
		@return アクティブなStage。存在しない場合はnullptr
		*/
		std::shared_ptr<Stage> GetActiveStage() const
		{
			return m_ActiveStage.lock();
		}

	private:
		// コピー禁止
		EngineCore(const EngineCore&) = delete;
		EngineCore& operator=(const EngineCore&) = delete;

		// ムーブ禁止
		EngineCore(EngineCore&&) = delete;
		EngineCore& operator=(EngineCore&&) = delete;
	};
}
//end basecross
