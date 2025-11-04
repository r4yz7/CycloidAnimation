
// CycloidAnimation.h: основной файл заголовка для приложения CycloidAnimation
//
#pragma once

#ifndef __AFXWIN_H__
	#error "включить pch.h до включения этого файла в PCH"
#endif

#include "resource.h"       // основные символы


// CCycloidAnimationApp:
// Сведения о реализации этого класса: CycloidAnimation.cpp
//

class CCycloidAnimationApp : public CWinAppEx
{
public:
	CCycloidAnimationApp() noexcept;


// Переопределение
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Реализация
	BOOL  m_bHiColorIcons;

	virtual void PreLoadState();
	virtual void LoadCustomState();
	virtual void SaveCustomState();

	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CCycloidAnimationApp theApp;
