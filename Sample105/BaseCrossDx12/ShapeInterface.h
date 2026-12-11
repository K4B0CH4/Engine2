/*!
@file ShapeInterface.h
@brief シェイプインターフェース
*/
#pragma once
#include "stdafx.h"

namespace basecross 
{
	class DefaultObject;

	class ShapeInterface 
	{
	public:
		//構築と破棄
		/*!
		@brief コンストラクタ
		*/

		ShapeInterface() {}
		/*!
		@brief デストラクタ
		*/
		virtual ~ShapeInterface() {}
		
		//操作
		/*!
		@brief OnUpdate処理
		@return	なし
		*/
		virtual void OnUpdate() = 0;

		/*!
		@brief OnUpdate2処理.<br />
		＊アップデート後処理
		＊純粋仮想関数にしない
		@return	なし
		*/
		virtual void OnUpdate2() {}

		/*!
		@brief	OnDraw処理
		@return	なし
		*/
		virtual void OnDraw() = 0;

		/*!
		@brief	破棄されるとき
		@return	なし
		*/
		virtual void OnDestroy() {}
	private:
		//コピー禁止
		ShapeInterface(const ShapeInterface&) = delete;
		ShapeInterface& operator=(const ShapeInterface&) = delete;
		//ムーブ禁止
		ShapeInterface(const ShapeInterface&&) = delete;
		ShapeInterface& operator=(const ShapeInterface&&) = delete;
	};
}