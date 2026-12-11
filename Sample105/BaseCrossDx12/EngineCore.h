/*!
@file EngineCore.h
@brief エンジンのコア機能
*/

#pragma once
#include "stdafx.h"

namespace basecross{
	class SceneInterface;

	class EngineCore
	{
	private:
		struct EngineCoreDeleter
		{
			void operator()(EngineCore* p) { delete p; }
		};
		static std::unique_ptr<EngineCore, EngineCoreDeleter> m_EngineCore;
		std::shared_ptr<SceneInterface> m_SceneInterface;	///< シーン
		std::weak_ptr<Stage> m_ActiveStage;
		enum class GameMode
		{
			Place,//配置モード
			Play,//プレイモード
		};

		GameMode m_GameMode;
		EngineCore();
		virtual ~EngineCore() {}
	public:


		/*!
		@brief	エンジンコアを作成
		@return なし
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
		void EngineCore::SetGameMode(GameMode mode)
		{
			m_GameMode = mode;
		}

		/*!
		@brief ゲームモードを取得
		@return 現在のゲームモード
		@return ゲームモード
		*/
		GameMode EngineCore::GetGameMode() const
		{
			return m_GameMode;
		}

		/*!
		@brief シーンの取得
		@tparam	T	シーンクラス
		@return	シーン
		*/

		template<typename T>
		std::shared_ptr<T> GetScene() const
		{
			try
			{
				auto Ptr = std::dynamic_pointer_cast<T>(m_SceneInterface);
				if (!Ptr)
				{
					std::wstring str = L"m_SceneInterfaceを";
					str += Util::GetWSTypeName<T>();
					str += L"型のシーンに型変換できません";
					throw BaseException(
						str,
						L"if(!dynamic_pointer_cast<T>(m_SceneInterface))",
						L"App::GetScene<T>()"
					);

				}
				return Ptr;
			}
			catch (...)
			{
				throw;
			}
		}

		void EngineCore::SetActiveStage(
			const std::shared_ptr<Stage>& stage)
		{
			m_ActiveStage = stage;
		}

		// アクティブなStageを取得
		std::shared_ptr<Stage> EngineCore::GetActiveStage() const
		{
			return m_ActiveStage.lock();
		}
	private:
		//コピー禁止
		EngineCore(const EngineCore&) = delete;
		EngineCore& operator=(const EngineCore&) = delete;
		//ムーブ禁止
		EngineCore(const EngineCore&&) = delete;
		EngineCore& operator=(const EngineCore&&) = delete;
	};

}
//end basecross
