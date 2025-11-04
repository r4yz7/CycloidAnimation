// CycloidAnimationView.cpp: реализация класса CCycloidAnimationView
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS можно определить в обработчиках фильтров просмотра реализации проекта ATL, эскизов
// и поиска; позволяет совместно использовать код документа в данным проекте.
#ifndef SHARED_HANDLERS
#include "CycloidAnimation.h"
#endif

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <math.h>
#define _USE_MATH_DEFINES

#include "CycloidAnimationDoc.h"
#include "CycloidAnimationView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CCycloidAnimationView

IMPLEMENT_DYNCREATE(CCycloidAnimationView, CView)

BEGIN_MESSAGE_MAP(CCycloidAnimationView, CView)
	// Стандартные команды печати
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CCycloidAnimationView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_ERASEBKGND()
	ON_COMMAND(ID_ZOOM_IN, &CCycloidAnimationView::OnZoomIn)
	ON_COMMAND(ID_ZOOM_OUT, &CCycloidAnimationView::OnZoomOut)
	ON_COMMAND(ID_ROTATE_LEFT, &CCycloidAnimationView::OnRotateLeft)
	ON_COMMAND(ID_ROTATE_RIGHT, &CCycloidAnimationView::OnRotateRight)
	ON_COMMAND(ID_ANIMATION_START, &CCycloidAnimationView::OnStartAnimation)
	ON_COMMAND(ID_ANIMATION_STOP, &CCycloidAnimationView::OnStopAnimation)
	ON_COMMAND(ID_RESET, &CCycloidAnimationView::OnReset)
END_MESSAGE_MAP()

// Создание или уничтожение CCycloidAnimationView

CCycloidAnimationView::CCycloidAnimationView() noexcept
{
	m_scale = 1.0f;
	m_rotation = 0.0f;
	m_animationAngle = 0.0f;
	m_wheelRadius = 2.0f;
	m_pointRadius = 0.2f;
	m_isAnimating = false;
	m_timerId = 0;
	m_hRC = NULL;
}

CCycloidAnimationView::~CCycloidAnimationView()
{
}

BOOL CCycloidAnimationView::OnEraseBkgnd(CDC* pDC){
	return TRUE;
}

BOOL CCycloidAnimationView::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style |= WS_CLIPCHILDREN | WS_CLIPSIBLINGS;

	return CView::PreCreateWindow(cs);
}

// Рисование CCycloidAnimationView

void CCycloidAnimationView::OnDraw(CDC* pDC)
{
	CCycloidAnimationDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
	DrawScene();
}

int CCycloidAnimationView::OnCreate(LPCREATESTRUCT lpCreateStruct) {
	if (CView::OnCreate(lpCreateStruct) == -1) {
		return -1;
	}
	InitializeOpenGL();
	return 0;
}

void CCycloidAnimationView::InitializeOpenGL() {
	CClientDC dc(this);
	SetupPixelFormat(&dc);
	m_hRC = wglCreateContext(dc.GetSafeHdc());
	if (!m_hRC) {
		AfxMessageBox(_T("Не вдалося створити OpenGL контекст"));
		return;
	}

	HDC hdc = dc.GetSafeHdc();
	if (wglMakeCurrent(hdc, m_hRC)) {
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glEnable(GL_DEPTH_TEST);
		glShadeModel(GL_SMOOTH);

		wglMakeCurrent(NULL, NULL);
	}
	else {
		AfxMessageBox(_T("wglMakeCurrent failed in InitializeOpenGL"));
	}
}



void CCycloidAnimationView::SetupPixelFormat(CDC* pDC)
{
	PIXELFORMATDESCRIPTOR pfd = {
		sizeof(PIXELFORMATDESCRIPTOR),  // Розмір структури
		1,                              // Версія
		PFD_DRAW_TO_WINDOW |            // Малюємо у вікно
		PFD_SUPPORT_OPENGL |            // Підтримка OpenGL
		PFD_DOUBLEBUFFER,               // Подвійна буферизація
		PFD_TYPE_RGBA,                  // Тип кольору RGBA
		24,                             // 24-бітний колір
		0, 0, 0, 0, 0, 0,              // Біти кольору (не використовуються)
		0, 0,                           // Альфа-канал
		0, 0, 0, 0, 0,                 // Аккумулятор (не використовується)
		32,                             // 32-бітний буфер глибини
		0,                              // Буфер трафарету
		0,                              // Буфер допоміжний
		PFD_MAIN_PLANE,                 // Головний шар
		0,                              // Резерв
		0, 0, 0                         // Маски шару
	};

	int pixelFormat = ChoosePixelFormat(pDC->GetSafeHdc(), &pfd);

	SetPixelFormat(pDC->GetSafeHdc(), pixelFormat, &pfd);
}

void CCycloidAnimationView::OnDestroy() {
	if (m_timerId != 0)
		KillTimer(m_timerId);
	if (m_hRC) {
		wglMakeCurrent(NULL, NULL);
		wglDeleteContext(m_hRC);
		m_hRC = NULL;
	}
	CView::OnDestroy();
}

void CCycloidAnimationView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);
	if (cy == 0) cy = 1;

	CClientDC dc(this);
	if (!wglMakeCurrent(dc.GetSafeHdc(), m_hRC)) return;

	glViewport(0, 0, cx, cy);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	double aspect = (double)cx / (double)cy;
	glOrtho(-20.0, 20.0, -10.0, 10.0, -10.0, 10.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	wglMakeCurrent(NULL, NULL);
}


void CCycloidAnimationView::DrawScene() {
	CClientDC dc(this);
	if (m_hRC == NULL) {
		InitializeOpenGL();
		if (m_hRC == NULL) return;
	}

	if (!wglMakeCurrent(dc.GetSafeHdc(), m_hRC)) {
		return;
	}
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();
	glColor3f(1.0f, 0.0f, 0.0f);
	glPointSize(10.0f);
	glBegin(GL_POINTS);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glEnd();

	glRotatef(m_rotation, 0.0f, 0.0f, 1.0f);
	glScalef(m_scale, m_scale, m_scale);

	DrawCoordinateSystem();
	DrawCycloidCurve();
	DrawWheel(m_animationAngle * m_wheelRadius, m_wheelRadius);

	SwapBuffers(dc.GetSafeHdc());

	wglMakeCurrent(NULL, NULL);
}

void CCycloidAnimationView::DrawCoordinateSystem() {
	glBegin(GL_LINES);
	glColor3f(1.0f, 0.0f, 0.0f);
	glVertex3f(-10.0f, 0.0f, 0.0f);
	glVertex3f(10.0f, 0.0f, 0.0f);

	glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(0.0f, -10.0f, 0.0f);
	glVertex3f(0.0f, 10.0f, 0.0f);

	glEnd();
}

void CCycloidAnimationView::DrawWheel(float centerX, float centerY)
{
	glColor3f(0.5f, 0.5f, 1.0f);
	glLineWidth(3.0f);

	glBegin(GL_LINE_LOOP);
	for (int i = 0; i < 360; i += 10)
	{
		float angle = i * 3.14159f / 180.0f;
		float x = centerX + m_wheelRadius * cos(angle);
		float y = centerY + m_wheelRadius * sin(angle);
		glVertex3f(x, y, 0.0f);
	}
	glEnd();

	glColor3f(0.7f, 0.7f, 0.7f);
	glLineWidth(1.0f);

	for (int i = 0; i < 360; i += 45)
	{
		DrawSpoke(i * 3.14159f / 180.0f);
	}

	glColor3f(1.0f, 0.0f, 0.0f);
	glPointSize(8.0f);
	glBegin(GL_POINTS);
	glVertex3f(centerX, centerY, 0.0f);
	glEnd();

	float pointAngle = -m_animationAngle;
	float pointX = centerX + m_wheelRadius * cos(pointAngle);
	float pointY = centerY + m_wheelRadius * sin(pointAngle);

	glColor3f(1.0f, 1.0f, 0.0f);
	glPointSize(10.0f);
	glBegin(GL_POINTS);
	glVertex3f(pointX, pointY, 0.0f);
	glEnd();

	glColor3f(1.0f, 1.0f, 0.0f);
	glLineWidth(2.0f);
	glBegin(GL_LINES);
	glVertex3f(centerX, centerY, 0.0f);
	glVertex3f(pointX, pointY, 0.0f);
	glEnd();
}

void CCycloidAnimationView::DrawSpoke(float angle)
{
	float centerX = m_animationAngle * m_wheelRadius;
	float centerY = m_wheelRadius;

	float endX = centerX + m_wheelRadius * cos(-m_animationAngle + angle);
	float endY = centerY + m_wheelRadius * sin(-m_animationAngle + angle);

	glBegin(GL_LINES);
	glVertex3f(centerX, centerY, 0.0f);
	glVertex3f(endX, endY, 0.0f);
	glEnd();
}
void CCycloidAnimationView::DrawCycloidCurve()
{
	glColor3f(0.0f, 1.0f, 1.0f);
	glLineWidth(2.0f);

	glBegin(GL_LINE_STRIP);
	for (float t = 0.0f; t <= m_animationAngle; t += 0.1f)
	{
		float x = m_wheelRadius * (t - sin(t));
		float y = m_wheelRadius * (1 - cos(t));
		glVertex3f(x, y, 0.0f);
	}
	glEnd();
}

void CCycloidAnimationView::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		m_animationAngle += 0.1f;

		if (m_animationAngle > 4 * 3.14159f)
		{
			m_animationAngle = 0.0f;
		}

		RedrawWindow();
	}
	CView::OnTimer(nIDEvent);
}
void CCycloidAnimationView::OnZoomIn()
{
	m_scale *= 1.2f;
	Invalidate(TRUE);    
	UpdateWindow();   
}
void CCycloidAnimationView::OnZoomOut()
{
	m_scale /= 1.2f;
	Invalidate(TRUE);   
	UpdateWindow();    
}

void CCycloidAnimationView::OnRotateLeft()
{
	m_rotation += 10.0f;
	Invalidate(TRUE);    
	UpdateWindow();    
}

void CCycloidAnimationView::OnRotateRight()
{
	m_rotation -= 10.0f;
	Invalidate(TRUE);   
	UpdateWindow();    
}
void CCycloidAnimationView::OnStartAnimation()
{
	if (!m_isAnimating)
	{
		m_timerId = SetTimer(1, 50, NULL);
		m_isAnimating = true;

		RedrawWindow();
	}
}

void CCycloidAnimationView::OnStopAnimation()
{
	if (m_isAnimating)
	{
		KillTimer(m_timerId);
		m_timerId = 0;
		m_isAnimating = false;
	}
}

void CCycloidAnimationView::OnReset()
{
	m_animationAngle = 0.0f;
	m_scale = 1.0f;
	m_rotation = 0.0f;
	Invalidate(TRUE);   
	UpdateWindow();     
}

// Печать CCycloidAnimationView


void CCycloidAnimationView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CCycloidAnimationView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// подготовка по умолчанию
	return DoPreparePrinting(pInfo);
}

void CCycloidAnimationView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: добавьте дополнительную инициализацию перед печатью
}

void CCycloidAnimationView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: добавьте очистку после печати
}

void CCycloidAnimationView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CCycloidAnimationView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// Диагностика CCycloidAnimationView

#ifdef _DEBUG
void CCycloidAnimationView::AssertValid() const
{
	CView::AssertValid();
}

void CCycloidAnimationView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CCycloidAnimationDoc* CCycloidAnimationView::GetDocument() const // встроена неотлаженная версия
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CCycloidAnimationDoc)));
	return (CCycloidAnimationDoc*)m_pDocument;
}
#endif //_DEBUG


// Обработчики сообщений CCycloidAnimationView