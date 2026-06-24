#pragma once
#include <QtWidgets>
class ViewerWidget :public QWidget {
	Q_OBJECT
private:
	QSize areaSize = QSize(0, 0);
	QImage* img = nullptr;
	QPainter* painter = nullptr;
	uchar* data = nullptr;

	bool drawLineActivated = false;
	QPoint drawLineBegin = QPoint(0, 0);

	bool newImage;
	bool move;

	bool error;
	//bool morePainting;
	

	//bool circle;
	//bool H;
	//bool B;
	//bool C;
	//int layerNumber;

public:
	ViewerWidget(QSize imgSize, QWidget* parent = Q_NULLPTR);
	~ViewerWidget();
	void resizeWidget(QSize size);

	QVector <QVector<float>> Z;

	//Image functions
	bool setImage(const QImage& inputImg);
	QImage* getImage() { return img; };
	bool isEmpty();
	bool changeSize(int width, int height);

	bool getMove() { return move; };
	void setMove(bool state) { this->move = state; };

	bool getNewImage() { return newImage; };
	void setNewImage(bool state) { this->newImage = state; };

	bool getError() { return error; };
	void setError(bool state) { this->error = state; };

	void setPixel(int x, int y, uchar r, uchar g, uchar b, uchar a = 255);
	void setPixel(int x, int y, double valR, double valG, double valB, double valA = 1.);
	void setPixel(int x, int y, const QColor& color);
	bool isInside(int x, int y) { return (x >= 0 && y >= 0 && x < img->width() && y < img->height()) ? true : false; }

	//Draw functions
	void drawLine(QPoint start, QPoint end, QColor color, int algType);
	void drawPolygon(QVector <QPoint> p, QColor color, int algType);
	void drawPolygonNew(QVector <QPoint> p, QColor color, int algType);
	void setDrawLineBegin(QPoint begin) { drawLineBegin = begin; }
	QPoint getDrawLineBegin() { return drawLineBegin; }
	void setDrawLineActivated(bool state) { drawLineActivated = state; }
	bool getDrawLineActivated() { return drawLineActivated; }
	void dda(QPoint newPointStart, QPoint newPointEnd, QColor color);
	void bresenhamov(QPoint newPointStart, QPoint newPointEnd, QColor color);
	void drawCircle(QVector <QPoint> c, QColor color);
	void drawQuadrangle(QVector <QPoint> p, QColor color, int algType);
	void colorTriangle(QPoint a, QPoint b, QPoint c, QColor cp, int layers);
	QVector <QPoint> LeftSideTrimming(QVector <QPoint> v, int xMin, QColor color, int algType);
	void ScanLine(QVector <QPoint> p, QColor color, int layers);
	void ScanLineTriangel(QVector<QPoint> triangel, QColor triangelsColor, int layers);




	//Get/Set functions
	uchar* getData() { return data; }
	void setDataPtr() { data = img->bits(); }
	void setPainter() { painter = new QPainter(img); }

	int getImgWidth() { return img->width(); };
	int getImgHeight() { return img->height(); };

	void clear();

public slots:
	void paintEvent(QPaintEvent* event) Q_DECL_OVERRIDE;
};