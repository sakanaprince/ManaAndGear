#pragma once

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#include <cassert>

class MemoryLeaksNotice
{
public:
	MemoryLeaksNotice()
	{
#ifdef _DEBUG
		// すでに1個作られていたらエラーで止める！
		assert(!s_isCreated && "MemoryLeaksNoticeは2つ以上作れません！");
		s_isCreated = true;

		_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
	}

	~MemoryLeaksNotice()
	{
#ifdef _DEBUG
		if (_CrtDumpMemoryLeaks())
		{
			_ASSERT_EXPR(false, L"メモリリークが検出されました！出力ウィンドウを確認してください。");
		}
		s_isCreated = false;
#endif
	}

	// コピー、ムーブ禁止
	MemoryLeaksNotice(const MemoryLeaksNotice&) = delete;
	MemoryLeaksNotice& operator=(const MemoryLeaksNotice&) = delete;
	MemoryLeaksNotice(MemoryLeaksNotice&&) = delete;
	MemoryLeaksNotice& operator=(MemoryLeaksNotice&&) = delete;

private:
#ifdef _DEBUG
	//新規作成を防ぐために
	inline static bool s_isCreated = false;
#endif
};

