class CCycloidAnimationView : public CView
{
protected:
	CCycloidAnimationView() noexcept;
	DECLARE_DYNCREATE(CCycloidAnimationView)

	// Атрибуты
public:
	CCycloidAnimationDoc* GetDocument() const;

	// Операции
public:

	// Переопределение
public:
	virtual void OnDraw(CDC* pDC);  
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

	// Реализация
public:
	virtual ~CCycloidAnimationView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

	// Созданные функции схемы сообщений
protected:
	HGLRC m_hRC;
	float m_scale;
	float m_rotation;
	float m_animationAngle;
	float m_wheelRadius;
	float m_pointRadius;
	UINT_PTR m_timerId;
	bool m_isAnimating;

	void InitializeOpenGL();
	void SetupPixelFormat(CDC* pDC);
	void DrawScene();
	void DrawWheel(float centerX, float centerY);
	void DrawCycloidCurve();
	void DrawCoordinateSystem();

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);

	afx_msg void OnZoomIn();
	afx_msg void OnZoomOut();
	afx_msg void OnRotateLeft();
	afx_msg void OnRotateRight();
	afx_msg void OnStartAnimation();
	afx_msg void OnStopAnimation();
	afx_msg void OnReset();

	DECLARE_MESSAGE_MAP()

private:
	void DrawSpoke(float angle);
};