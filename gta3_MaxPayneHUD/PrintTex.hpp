
#include "ShapeHelper.h"
#include "Utils.hpp"



void PrintRotatedTexYval(RwTexture* pTex, Point& PrintCenterPoint, float fDegree, float Scalex = 1.0f, float Scaley = 1.0f, Point* FrameSize = nullptr, float Yval = 1.0f, float transparent = 1.0f)
{
	if (!pTex) { return; }

	if (Yval < 0.0f) { Yval = 0.0f; }
	if (Yval > 1.0f) { Yval = 1.0f; }

	if (transparent < 0.0f) { transparent = 0.0f; }
	if (transparent > 1.0f) { transparent = 1.0f; }

	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, pTex->raster);

	// Получение размеров текстуры и окна
	Point* lpFrameSize = FrameSize ? FrameSize : new Point(pTex->raster->originalWidth * Scalex, pTex->raster->originalHeight * Scaley);

	float adjustedHeight1 = lpFrameSize->y * Yval; // wtf?
	float adjustedHeight2 = lpFrameSize->y * (1.0f - Yval);
	//adjustedHeight = 0.0f;

	// x0 y0 правый нижний угол экрана точка отсчёта !!!!!
	// эффект супующиеся часов тектурка полных часов обрезается сверху вниз
	// +adjustedHeight2 растёт вверх framesize
	// -adjustedHeight2 уменьшаеться framesize [так как нужно]
	CRect screenRect(
		SCREEN_COORD_RIGHT(PrintCenterPoint.x + (lpFrameSize->x / 2.0f)), // X-координата верхнего левого угла на экране
		SCREEN_COORD_BOTTOM((PrintCenterPoint.y + (lpFrameSize->y / 2.0f)) - adjustedHeight2), // Y-координата верхнего левого угла на экране

		SCREEN_COORD_RIGHT(PrintCenterPoint.x - (lpFrameSize->x / 2.0f)), // X-координата правого нижнего угла на экране
		SCREEN_COORD_BOTTOM(PrintCenterPoint.y - (lpFrameSize->y / 2.0f)) // Y-координата правого нижнего угла на экране
	);	

	// Отрисовка текстуры с вращением
	ShapeHelper::DrawRotatedTexturedRectangle(
		screenRect,                                      // Координаты на экране
		SCREEN_COORD_RIGHT(PrintCenterPoint.x),         // Точка вращения X
		SCREEN_COORD_BOTTOM(PrintCenterPoint.y),        // Точка вращения Y
		fDegree,                                        // Угол вращения
		//CRGBA(255, 255, 255, 255),                    // Цвет текстуры
		CRGBA(255, 255, 255, (transparent * 255.0f)),	// Цвет текстуры
		0.0f, 1.0f - Yval,                              // левый верхний
		1.0f, 1.0f - Yval,                              // правый верхний
		0.0f, 1.0f,                                     // левый нижний
		1.0f, 1.0f                                      // правый нижний
	);

	if (!FrameSize) { delete lpFrameSize; } // Очистка памяти, если указатель FrameSize не передан
	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0); // Сброс состояния рендера
}


// просто рисовать
void PrintRotatedTex(RwTexture* pTex, Point& PrintCenterPoint, float fDegree, float Scalex = 1.0f, float Scaley = 1.0f, Point* FrameSize = nullptr, float transparent = 1.0f)
{
	// можно добавить скейл текстуры, оффсеты по текстуре 0.0 1.0
	if (!pTex) { return; } // pFrameSize размер подокошка, null = размеры tex

	if (transparent < 0.0f) { transparent = 0.0f; }
	if (transparent > 1.0f) { transparent = 1.0f; }

	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, pTex->raster);
	Point* lpTexSize = new Point(pTex->raster->originalWidth, pTex->raster->originalHeight);
	Point* lpFrameSize = FrameSize ? FrameSize : new Point(pTex->raster->originalWidth * Scalex, pTex->raster->originalHeight * Scaley);

	CRect screenRect( // выделяем область подокошка в игре
		SCREEN_COORD_RIGHT(PrintCenterPoint.x + (lpFrameSize->x / 2.0f)),     // X-координата верхнего левого угла на экране
		SCREEN_COORD_BOTTOM(PrintCenterPoint.y + (lpFrameSize->y / 2.0f)),    // Y-координата верхнего левого угла на экране

		SCREEN_COORD_RIGHT(PrintCenterPoint.x - (lpFrameSize->x / 2.0f)),              // X-координата правого нижнего угла на экране
		SCREEN_COORD_BOTTOM(PrintCenterPoint.y - (lpFrameSize->y / 2.0f))              // Y-координата правого нижнего угла на экране
	);

	ShapeHelper::DrawRotatedTexturedRectangle( // 0.0 1.0 отрисовка полной tex 0.5 будет половина точки
		screenRect,								  // Координаты на экране (игры)
		SCREEN_COORD_RIGHT(PrintCenterPoint.x), SCREEN_COORD_BOTTOM(PrintCenterPoint.y), // точка вращения
		fDegree,
		//CRGBA(255, 255, 255, 255),				  // Цвет текстуры
		CRGBA(255, 255, 255, (transparent * 255.0f)), // Цвет текстуры
		0.0f, 0.0f, // FLX FLY // 0.0 начало текстуры, 1.0 конец
		1.0f, 0.0f, // FRX FRY // 512*512 tex 0.5 будет 256*256
		0.0f, 1.0f, // RLX RLY // это для рисовки подтекстур из tex
		1.0f, 1.0f  // RRX RRY
	);

	if (!FrameSize) { delete lpFrameSize; } // do not remove FrameSize pointer
	delete lpTexSize;
	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
}

// bugly
//void PrintRotatedTex(RwTexture* pTex, Point& PrintCenterPoint, float fDegree, float Scalex = 1.0f, float Scaley = 1.0f, Point* FrameSize = nullptr, float Yval = 1.0f)
//{
//	// можно добавить скейл текстуры, оффсеты по текстуре 0.0 1.0
//	if (!pTex) { return; } // pFrameSize размер подокошка, null = размеры tex
//	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, pTex->raster);
//	Point* lpTexSize = new Point(pTex->raster->originalWidth, pTex->raster->originalHeight);
//	Point* lpFrameSize = FrameSize ? FrameSize : new Point(pTex->raster->originalWidth * Scalex, pTex->raster->originalHeight * Scaley * Yval);
//
//	CRect screenRect( // выделяем область подокошка в игре
//		SCREEN_COORD_RIGHT(PrintCenterPoint.x + (lpFrameSize->x / 2.0f)),     // X-координата верхнего левого угла на экране
//		SCREEN_COORD_BOTTOM((PrintCenterPoint.y * Yval) + (lpFrameSize->y / 2.0f)),    // Y-координата верхнего левого угла на экране
//
//		SCREEN_COORD_RIGHT(PrintCenterPoint.x - (lpFrameSize->x / 2.0f)),              // X-координата правого нижнего угла на экране
//		SCREEN_COORD_BOTTOM((PrintCenterPoint.y * Yval) - (lpFrameSize->y / 2.0f))              // Y-координата правого нижнего угла на экране
//	);
//
//	ShapeHelper::DrawRotatedTexturedRectangle( // 0.0 1.0 отрисовка полной tex 0.5 будет половина точки
//		screenRect,								  // Координаты на экране (игры)
//		SCREEN_COORD_RIGHT(PrintCenterPoint.x), SCREEN_COORD_BOTTOM(PrintCenterPoint.y), // точка вращения
//		fDegree,
//		CRGBA(255, 255, 255, 255),				  // Цвет текстуры
//		0.0f, 1.0f - Yval, // FLX FLY // 0.0 начало текстуры, 1.0 конец
//		1.0f, 1.0f - Yval, // FRX FRY // 512*512 tex 0.5 будет 256*256
//		0.0f, 1.0f, // RLX RLY // это для рисовки подтекстур из tex
//		1.0f, 1.0f  // RRX RRY
//	);
//
//	if (!FrameSize) { delete lpFrameSize; } // do not remove FrameSize pointer
//	delete lpTexSize;
//	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
//}

// PrintCenterPoint 0, 0 [RR!!]
/*void PrintRotatedTex(RwTexture* pTex, Point& PrintCenterPoint, float fDegree, float Scalex = 1.0f, float Scaley = 1.0f, Point* FrameSize = nullptr, float Yval = 1.0f)
{
	// можно добавить скейл текстуры, оффсеты по текстуре 0.0 1.0
	if (!pTex) { return; } // pFrameSize размер подокошка, null = размеры tex
	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, pTex->raster);
	Point* lpTexSize = new Point(pTex->raster->originalWidth, pTex->raster->originalHeight);
	Point* lpFrameSize = FrameSize ? FrameSize : new Point(pTex->raster->originalWidth * Scalex, pTex->raster->originalHeight * Scaley * Yval);
	//DumpTexSize(pTex);
	//std::cout << "pTex: 0x" << pTex << "\n";




	// РАБОЧИЙ !!!!!!!!!!!!!!!
	//CRect screenRect( // выделяем область подокошка в игре
	//	SCREEN_COORD_RIGHT(PrintCenterPoint.x + (lpFrameSize->x / 2.0f)),     // X-координата верхнего левого угла на экране
	//	SCREEN_COORD_BOTTOM(PrintCenterPoint.y + (lpFrameSize->y / 2.0f)),    // Y-координата верхнего левого угла на экране

	//	SCREEN_COORD_RIGHT(PrintCenterPoint.x - (lpFrameSize->x / 2.0f)),              // X-координата правого нижнего угла на экране
	//	SCREEN_COORD_BOTTOM(PrintCenterPoint.y - (lpFrameSize->y / 2.0f))              // Y-координата правого нижнего угла на экране
	//);



	CRect screenRect( // выделяем область подокошка в игре
		SCREEN_COORD_RIGHT(PrintCenterPoint.x + (lpFrameSize->x / 2.0f)),     // X-координата верхнего левого угла на экране
		SCREEN_COORD_BOTTOM((PrintCenterPoint.y * Yval) + (lpFrameSize->y / 2.0f)),    // Y-координата верхнего левого угла на экране

		SCREEN_COORD_RIGHT(PrintCenterPoint.x - (lpFrameSize->x / 2.0f)),              // X-координата правого нижнего угла на экране
		SCREEN_COORD_BOTTOM((PrintCenterPoint.y * Yval)- (lpFrameSize->y / 2.0f))              // Y-координата правого нижнего угла на экране
	);

	//float FLX = (SZ_SPRITE.x - SZ_TXD_ELEMENT.x);
	//float FLY = (SZ_SPRITE.y - SZ_TXD_ELEMENT.y);

	//float FRX = SZ_SPRITE.x;
	//float FRY = (SZ_SPRITE.y - SZ_TXD_ELEMENT.y);

	//float RLX = (SZ_SPRITE.x - SZ_TXD_ELEMENT.x);
	//float RLY = SZ_SPRITE.y;

	//float RRX = SZ_SPRITE.x;
	//float RRY = SZ_SPRITE.y;


	//ShapeHelper::DrawTexturedRectangle(
	//	screenRect,								  // Координаты на экране (игры)
	//	CRGBA(255, 255, 255, 255),				  // Цвет текстуры
	//	(FLX / lpTexSize->x), (FLY / lpTexSize->y), // Текстурные координаты верхнего левого угла на спрайте
	//	(FRX / lpTexSize->x), (FRY / lpTexSize->y), // Текстурные координаты верхнего правого угла на спрайте

	//	(RLX / lpTexSize->x), (RLY / lpTexSize->y), // Текстурные координаты нижнего левого угла на спрайте
	//	(RRX / lpTexSize->x), (RRY / lpTexSize->y)  // Текстурные координаты нижнего правого угла на спрайте
	//);

	//ShapeHelper::DrawTexturedRectangle( // 0.0 1.0 отрисовка полной tex 0.5 будет половина точки
	//	screenRect,								  // Координаты на экране (игры)
	//	CRGBA(255, 255, 255, 255),				  // Цвет текстуры
	//	0.0f, 0.0f, // FLX FLY // 0.0 начало текстуры, 1.0 конец
	//	1.0f, 0.0f, // FRX FRY // 512*512 tex 0.5 будет 256*256
	//	0.0f, 1.0f, // RLX RLY // это для рисовки подтекстур из tex
	//	1.0f, 1.0f  // RRX RRY
	//);




	ShapeHelper::DrawRotatedTexturedRectangle( // 0.0 1.0 отрисовка полной tex 0.5 будет половина точки
		screenRect,								  // Координаты на экране (игры)
		SCREEN_COORD_RIGHT(PrintCenterPoint.x), SCREEN_COORD_BOTTOM(PrintCenterPoint.y), // точка вращения
		fDegree,
		CRGBA(255, 255, 255, 255),				  // Цвет текстуры
		0.0f, 1.0f - Yval, // FLX FLY // 0.0 начало текстуры, 1.0 конец
		1.0f, 1.0f - Yval, // FRX FRY // 512*512 tex 0.5 будет 256*256
		0.0f, 1.0f, // RLX RLY // это для рисовки подтекстур из tex
		1.0f, 1.0f  // RRX RRY
	);

	// РАБОЧИЙ !!!!!!!!!!!!!!!
	//ShapeHelper::DrawRotatedTexturedRectangle( // 0.0 1.0 отрисовка полной tex 0.5 будет половина точки
	//	screenRect,								  // Координаты на экране (игры)
	//	SCREEN_COORD_RIGHT(PrintCenterPoint.x), SCREEN_COORD_BOTTOM(PrintCenterPoint.y), // точка вращения
	//	fDegree,
	//	CRGBA(255, 255, 255, 255),				  // Цвет текстуры
	//	0.0f, 0.0f, // FLX FLY // 0.0 начало текстуры, 1.0 конец
	//	1.0f, 0.0f, // FRX FRY // 512*512 tex 0.5 будет 256*256
	//	0.0f, 1.0f, // RLX RLY // это для рисовки подтекстур из tex
	//	1.0f, 1.0f  // RRX RRY
	//);

	if (!FrameSize) { delete lpFrameSize; } // do not remove FrameSize pointer
	delete lpTexSize;
	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
}*/

void PrintTex(RwTexture* pTex, Point& PrintCenterPoint, float Scalex = 1.0f, float Scaley = 1.0f, Point* FrameSize = nullptr)
{
	if (!pTex) { return; }
	PrintRotatedTex(pTex, PrintCenterPoint, 0.0f, Scalex, Scaley, FrameSize);
}