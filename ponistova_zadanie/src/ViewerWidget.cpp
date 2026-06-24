#include   "ViewerWidget.h"

ViewerWidget::ViewerWidget(QSize imgSize, QWidget* parent)
	: QWidget(parent)
{
	setAttribute(Qt::WA_StaticContents);
	setMouseTracking(true);
	if (imgSize != QSize(0, 0)) {
		img = new QImage(imgSize, QImage::Format_ARGB32);
		img->fill(Qt::white);
		resizeWidget(img->size());
		setPainter();
		setDataPtr();
	}
}
ViewerWidget::~ViewerWidget()
{
	delete painter;
	delete img;
}
void ViewerWidget::resizeWidget(QSize size)
{
	this->resize(size);
	this->setMinimumSize(size);
	this->setMaximumSize(size);
}

//Image functions
bool ViewerWidget::setImage(const QImage& inputImg)
{
	if (img != nullptr) {
		delete painter;
		delete img;
	}
	img = new QImage(inputImg);
	if (!img) {
		return false;
	}
	resizeWidget(img->size());
	setPainter();
	setDataPtr();
	update();

	return true;
}
bool ViewerWidget::isEmpty()
{
	if (img == nullptr) {
		return true;
	}

	if (img->size() == QSize(0, 0)) {
		return true;
	}
	return false;
}

bool ViewerWidget::changeSize(int width, int height)
{
	QSize newSize(width, height);

	if (newSize != QSize(0, 0)) {
		if (img != nullptr) {
			delete painter;
			delete img;
		}

		img = new QImage(newSize, QImage::Format_ARGB32);
		if (!img) {
			return false;
		}
		img->fill(Qt::white);
		resizeWidget(img->size());
		setPainter();
		setDataPtr();
		update();
	}

	return true;
}

void ViewerWidget::setPixel(int x, int y, uchar r, uchar g, uchar b, uchar a)
{
	r = r > 255 ? 255 : (r < 0 ? 0 : r);
	g = g > 255 ? 255 : (g < 0 ? 0 : g);
	b = b > 255 ? 255 : (b < 0 ? 0 : b);
	a = a > 255 ? 255 : (a < 0 ? 0 : a);

	size_t startbyte = y * img->bytesPerLine() + x * 4;
	data[startbyte] = b;
	data[startbyte + 1] = g;
	data[startbyte + 2] = r;
	data[startbyte + 3] = a;
}
void ViewerWidget::setPixel(int x, int y, double valR, double valG, double valB, double valA)
{
	valR = valR > 1 ? 1 : (valR < 0 ? 0 : valR);
	valG = valG > 1 ? 1 : (valG < 0 ? 0 : valG);
	valB = valB > 1 ? 1 : (valB < 0 ? 0 : valB);
	valA = valA > 1 ? 1 : (valA < 0 ? 0 : valA);

	size_t startbyte = y * img->bytesPerLine() + x * 4;
	data[startbyte] = static_cast<uchar>(255 * valB);
	data[startbyte + 1] = static_cast<uchar>(255 * valG);
	data[startbyte + 2] = static_cast<uchar>(255 * valR);
	data[startbyte + 3] = static_cast<uchar>(255 * valA);
}
void ViewerWidget::setPixel(int x, int y, const QColor& color)
{
	if (color.isValid()) {
		size_t startbyte = y * img->bytesPerLine() + x * 4;

		data[startbyte] = color.blue();
		data[startbyte + 1] = color.green();
		data[startbyte + 2] = color.red();
		data[startbyte + 3] = color.alpha();
	}
}



void ViewerWidget::clear()
{
	img->fill(Qt::white);
	update();
	
}

//Slots
void ViewerWidget::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	QRect area = event->rect();
	painter.drawImage(area, *img, area);
}


void ViewerWidget::drawLine(QPoint start, QPoint end, QColor color, int algType)
{

	if (algType == 0) {
		dda(start, end, color);
	}
	if (algType == 1) {
		bresenhamov(start, end, color);
	}
	for (int i = 0; i < 500; i++) {
		for (int j = 0; j < Z[i].size(); j++) {
			Z[i][j] = -DBL_MAX;
		}
	}
	update();
}


void ViewerWidget::dda(QPoint start, QPoint end, QColor color) {
	float x1, y1, m, m1, m2;
	QPoint newPointStart;
	QPoint newPointEnd;
	int i = 1;
	m1 = end.y() - start.y();
	m2 = end.x() - start.x();
	m = m1 / m2;
	if (abs(m) > 1) {
		if (end.y() < start.y()) {
			newPointStart.setX(end.x());
			newPointStart.setY(end.y());
			newPointEnd.setX(start.x());
			newPointEnd.setY(start.y());
		}
		else {
			newPointStart.setX(start.x());
			newPointStart.setY(start.y());
			newPointEnd.setX(end.x());
			newPointEnd.setY(end.y());
		}
		x1 = newPointStart.x();
		y1 = newPointStart.y();
		setPixel((int)(x1 + 0.5), y1, color);
		while (y1 < newPointEnd.y()) {
			x1 = newPointStart.x() + i / (float)m;
			y1 = newPointStart.y() + i;
			setPixel((int)(x1 + 0.5), y1, color);
			i++;
		}
	}
	else {
		if (end.x() < start.x()) {
			newPointStart.setX(end.x());
			newPointStart.setY(end.y());
			newPointEnd.setX(start.x());
			newPointEnd.setY(start.y());
		}
		else {
			newPointStart.setX(start.x());
			newPointStart.setY(start.y());
			newPointEnd.setX(end.x());
			newPointEnd.setY(end.y());
		}
		x1 = newPointStart.x();
		while (x1 < newPointEnd.x()) {
			x1 = newPointStart.x() + i;
			y1 = newPointStart.y() + m * i;
			setPixel(x1, (int)(y1 + 0.5), color);
			i++;
		}
	}
}
void ViewerWidget::bresenhamov(QPoint start, QPoint end, QColor color) {
	int k1, k2;
	double p1, p;
	float x1, y1, m, m1, m2;
	int i = 1;
	QPoint newPointStart;
	QPoint newPointEnd;
	m1 = end.y() - start.y();
	m2 = end.x() - start.x();
	m = m1 / m2;
	if (fabs(m) > 1) {
		if (end.y() < start.y()) {
			newPointStart.setX(end.x());
			newPointStart.setY(end.y());
			newPointEnd.setX(start.x());
			newPointEnd.setY(start.y());
		}
		else {
			newPointStart.setX(start.x());
			newPointStart.setY(start.y());
			newPointEnd.setX(end.x());
			newPointEnd.setY(end.y());
		}
		k1 = 2 * (newPointEnd.x() - newPointStart.x());
		if (m > 1) {
			k2 = k1 - 2 * (newPointEnd.y() - newPointStart.y());
			p1 = k1 - (newPointEnd.y() - newPointStart.y());
			x1 = newPointStart.x();
			y1 = newPointStart.y();
			setPixel((int)(x1 + 0.5), y1, color);
			while (y1 < newPointEnd.y()) {
				y1++;
				if (p1 > 0) {
					x1++;
					p1 = p1 + k2;
				}
				else {
					p1 = p1 + k1;
				}
				setPixel((int)(x1 + 0.5), y1, color);
			}
		}
		else {
			k2 = k1 + 2 * (newPointEnd.y() - newPointStart.y());
			p1 = k1 + (newPointEnd.y() - newPointStart.y());
			x1 = newPointStart.x();
			y1 = newPointStart.y();
			setPixel((int)(x1 + 0.5), y1, color);
			while (y1 < newPointEnd.y()) {
				y1++;
				if (p1 < 0) {
					x1 = x1 - 1;
					p1 = p1 + k2;
				}
				else {
					p1 = p1 + k1;
				}
				setPixel((int)(x1 + 0.5), y1, color);
			}
		}
	}
	else if (m > 0 && m < 1) {
		if (end.x() < start.x()) {
			newPointStart.setX(end.x());
			newPointStart.setY(end.y());
			newPointEnd.setX(start.x());
			newPointEnd.setY(start.y());
		}
		else {
			newPointStart.setX(start.x());
			newPointStart.setY(start.y());
			newPointEnd.setX(end.x());
			newPointEnd.setY(end.y());
		}
		k1 = 2 * (newPointEnd.y() - newPointStart.y());
		k2 = k1 - 2 * (newPointEnd.x() - newPointStart.x());
		p1 = k1 - (newPointEnd.x() - newPointStart.x());
		x1 = newPointStart.x();
		y1 = newPointStart.y();
		setPixel(x1, (int)(y1 + 0.5), color);
		while (x1 < newPointEnd.x()) {
			x1++;
			if (p1 > 0) {
				y1++;
				p1 += k2;
			}
			else {
				p1 += k1;
			}
			setPixel(x1, (int)(y1 + 0.5), color);
		}

	}
	else if (m <= 0 && m > -1) {
		if (end.x() < start.x()) {
			newPointStart.setX(end.x());
			newPointStart.setY(end.y());
			newPointEnd.setX(start.x());
			newPointEnd.setY(start.y());
		}
		else {
			newPointStart.setX(start.x());
			newPointStart.setY(start.y());
			newPointEnd.setX(end.x());
			newPointEnd.setY(end.y());
		}
		k1 = 2 * (newPointEnd.y() - newPointStart.y());
		k2 = k1 + 2 * (newPointEnd.x() - newPointStart.x());
		p1 = k1 + (newPointEnd.x() - newPointStart.x());
		x1 = newPointStart.x();
		y1 = newPointStart.y();
		setPixel(x1, (int)(y1 + 0.5), color);
		while (x1 < newPointEnd.x()) {
			x1++;
			if (p1 < 0) {
				y1 = y1 - 1;
				p1 += k2;
			}
			else {
				p1 += k1;
			}
			setPixel(x1, (int)(y1 + 0.5), color);
		}
	}

}

void ViewerWidget::drawPolygon(QVector <QPoint> p, QColor color, int algType) {
	if (p.size() >= 1) {
		QVector<QPoint> points = p;

		if (points.size() > 1) {
			for (size_t i = 0; i < points.size() - 1; i++) {
				drawLine(points.at(i), points.at(i + 1), color, algType);
			}
		}
	}
}

void ViewerWidget::drawPolygonNew(QVector <QPoint> p, QColor color, int algType) {
	if (p.size() >= 1) {
		QVector<QPoint> points = p;

		if (points.size() > 1) {
			for (size_t i = 0; i < points.size() - 1; i++) {
				drawLine(points.at(i), points.at(i + 1), color, algType);
			}
			drawLine(points.at(0), points.at(points.size()-1), color, algType);
		}
	}
}

void ViewerWidget::drawCircle(QVector <QPoint> c, QColor color) {
	float p, r, dvaX = 3, dvaY, x = 0, y;
	r = sqrt(pow(c[1].x() - c[0].x(), 2) + pow(c[1].y() - c[0].y(), 2));
	p = 1 - r;
	dvaY = 2 * r - 2;
	y = r;
	while (x <= y) {
		int X = (int)(x + 0.5);
		int Y = (int)(y + 0.5);
		setPixel(X + c[0].x(), Y + c[0].y(), color);
		setPixel(Y + c[0].x(), X + c[0].y(), color);
		setPixel(Y + c[0].x(), c[0].y() - X, color);
		setPixel(c[0].x() - X, Y + c[0].y(), color);
		setPixel(c[0].x() - X, c[0].y() - Y, color);
		setPixel(c[0].x() - Y, c[0].y() - X, color);
		setPixel(c[0].x() - Y, X + c[0].y(), color);
		setPixel(X + c[0].x(), c[0].y() - Y, color);

		if (p > 0) {
			p += -dvaY;
			y -= 1;
			dvaY -= 2;
		}
		p += dvaX;
		dvaX += 2;
		x += 1;

	}

}


void ViewerWidget::drawQuadrangle(QVector <QPoint> p, QColor color, int algType) {
	QVector <QPoint> docasne;
	docasne.resize(4);

	docasne[0].setX(p[0].x());
	docasne[0].setY(p[0].y());

	docasne[1].setX(p[0].x());
	docasne[1].setY(p[1].y());

	docasne[2].setX(p[1].x());
	docasne[2].setY(p[1].y());

	docasne[3].setX(p[1].x());
	docasne[3].setY(p[0].y());

	int layer = 0;
	drawPolygonNew(docasne, color, algType);

	while (docasne.size() > 0) {
		docasne.removeLast();
	}


}

QVector <QPoint> ViewerWidget::LeftSideTrimming(QVector <QPoint> v, int xMin, QColor color, int algType) {
	QVector <QPoint> W;
	QPoint P;
	QPoint s;
	float docasne, docasneX, docasneY;
	s.setX(v[v.length() - 1].x());
	s.setY(v[v.length() - 1].y());
	int i = 0;
	while (i < v.length()) {
		if (v[i].x() >= xMin) {
			if (s.x() >= xMin) {
				W.append(v[i]);
			}
			else {
				P.setX(xMin);
				docasne = s.y() + (xMin - s.x()) * (v[i].y() - s.y()) / (float)(v[i].x() - s.x());
				P.setY((int)docasne);
				W.append(P);
				W.append(v[i]);
			}
		}
		else {
			if (s.x() >= xMin) {
				P.setX(xMin);
				docasne = s.y() + (xMin - s.x()) * (v[i].y() - s.y()) / (float)(v[i].x() - s.x());
				P.setY((int)docasne);
				W.append(P);
			}
		}
		s.setX(v[i].x());
		s.setY(v[i].y());
		i++;
	}
	return W;
}


struct Point {
	int x;
	int y;
};


bool compare(const QVector<QPoint>& e1, const QVector<QPoint>& e2) {
	return e1[0].y() < e2[0].y();
}

bool compare4(const QVector<float>& zah1, const QVector<float>& zah2) {
	return zah1[1] < zah2[1];
}



bool compare6(const QPoint& e1, const QPoint& e2) {
	return e1.y() < e2.y();
}

void ViewerWidget::colorTriangle(QPoint a, QPoint b, QPoint c, QColor cp, int layers) {
	QVector <QPoint> e1, e2;
	QVector <QVector3D> docasne;
	QVector <float>m;
	float w1, w2, m1, m2;
	float y, yMax, x1, x2, x;
	e1.resize(2);
	e2.resize(2);
	float d1, d2, d3;
	d1 = fabs(a.y() - b.y());
	d2 = fabs(b.y() - c.y());
	d3 = fabs(c.y() - a.y());
	if (d1 > d2) {
		e1[0] = a;
		e1[1] = b;
		if (d3 > d2) {
			e2[0] = a;
			e2[1] = c;
		}
		else {
			e2[0] = b;
			e2[1] = c;
		}
	}
	else {
		e1[0] = b;
		e1[1] = c;
		e2[0] = a;
		e2[1] = c;
	}
	std::sort(e1.begin(), e1.end(), compare6);
	std::sort(e2.begin(), e2.end(), compare6);
	m1 = (e1[1].y() - e1[0].y()) / (float)(e1[1].x() - e1[0].x());
	m2 = (e2[1].y() - e2[0].y()) / (float)(e2[1].x() - e2[0].x());
	if (m1 == 0) {
		w1 = DBL_MAX;
	}
	else {
		w1 = 1 / (float)m1;
	}
	if (m2 == 0) {
		w2 = DBL_MAX;
	}
	else {
		w2 = 1 / (float)m2;
	}
	y = e1[0].y();
	yMax = e1[1].y();
	x1 = e1[0].x();
	x2 = e2[0].x();
	QVector3D qvector;
	qvector.setX((int)(e1[1].x() + 0.5));
	qvector.setY((int)(yMax + 0.5));
	docasne.resize(4);
	float xw;
	int z_i;
	while (y < yMax) {
		if (x1 != x2) {
			docasne[0].setX((int)(x1 + 0.5));
			docasne[0].setY((int)(y + 0.5));
			docasne[1].setX((int)(x2 + 0.5));
			docasne[1].setY((int)(y + 0.5));
			if (docasne[0].x() < docasne[1].x()) {
				docasne[2].setX((int)(x1 + 0.5));
				docasne[2].setY((int)(y + 0.5));
				docasne[2].setZ(layers);
				docasne[3].setX((int)(x2 + 0.5));
				docasne[3].setY((int)(y + 0.5));
				docasne[3].setZ(layers);
				xw = w1;
			}
			else {
				docasne[2].setX((int)(x2 + 0.5));
				docasne[2].setY((int)(y + 0.5));
				docasne[2].setZ(layers);
				docasne[3].setX((int)(x1 + 0.5));
				docasne[3].setY((int)(y + 0.5));
				docasne[3].setZ(layers);
				xw = w2;
			}
			while (docasne[2].x()<= docasne[3].x()) {

				z_i = layers;
				if (z_i > Z[docasne[2].x()][docasne[2].y()]) {
					Z[docasne[2].x()][docasne[2].y()] = z_i;
					setPixel(docasne[2].x(), docasne[2].y(), cp);
				}
				docasne[2].setX(docasne[2].x() + 1);
			}
		}
		x1 += w1;
		x2 += w2;
		y++;
	}
}


void ViewerWidget::ScanLineTriangel(QVector<QPoint> triangel, QColor triangelsColor, int layers) {
	QPoint P1;
	float m1, m2, m;
	int k = 0;
	std::sort(triangel.begin(), triangel.end(), [](const QPoint& a, const QPoint& b) {
		return a.y() < b.y();
		});


	if (triangel[0].y() == triangel[1].y()) {
		colorTriangle(triangel[0], triangel[1], triangel[2], triangelsColor, layers);
	}
	else if (triangel[1].y() == triangel[2].y()) {
		colorTriangle(triangel[0], triangel[1], triangel[2], triangelsColor, layers);
	}
	else {
		m1 = triangel[2].y() - triangel[0].y();
		m2 = triangel[2].x() - triangel[0].x();
		if (m2 != 0) {
			m = m1 / (float)m2;
			P1.setX((triangel[1].y() - triangel[0].y()) / (float)m + triangel[0].x());
		}
		else {
			m = 0;
			P1.setX(triangel[0].x());
		}
		P1.setY(triangel[1].y());


		if (triangel[1].x() < P1.x()) {
			colorTriangle(triangel[0], triangel[1], P1, triangelsColor, layers);
			colorTriangle(triangel[1], P1, triangel[2], triangelsColor, layers);
		}
		else {
			colorTriangle(triangel[0], P1, triangel[1], triangelsColor, layers);
			colorTriangle(P1, triangel[1], triangel[2], triangelsColor, layers);
		}
	}

}


void ViewerWidget::ScanLine(QVector <QPoint> p, QColor color, int layers) {
	QVector <QVector<QPoint>> ei;
	float docasneX, docasneY, m1, m2, yMin, yMax, y, delta;
	int z_i = layers;
	QVector <float> m;
	QVector <QVector<float>> th;
	QVector <QVector<float>> zah;
	QVector <QVector3D> docasne;
	docasne.resize(2);
	QVector <QPoint> a;
	a.resize(2);
	ei.resize(p.size());
	m.resize(ei.size());
	for (int i = 0; i < p.size() - 1; i++) {
		ei[i].append(p[i]);
		ei[i].append(p[i + 1]);
	}
	ei[p.size() - 1].append(p[p.size() - 1]);
	ei[p.size() - 1].append(p[0]);

	for (int i = 0; i < ei.size(); i++) {
		if (ei[i][0].y() > ei[i][1].y()) {
			docasneX = ei[i][0].x();
			docasneY = ei[i][0].y();
			ei[i][0].setX(ei[i][1].x());
			ei[i][0].setY(ei[i][1].y());
			ei[i][1].setX(docasneX);
			ei[i][1].setY(docasneY);
		}
	}
	std::sort(ei.begin(), ei.end(), compare);

	for (int i = 0; i < ei.size(); i++) {
		m2 = ei[i][1].y() - ei[i][0].y();
		m1 = ei[i][1].x() - ei[i][0].x();
		if (m1 != 0) {
			m[i] = m2 / (float)m1;
		}
		else if (m1 == 0) {
			//m[i] = DBL_MAX;
			m[i] = 0;
		}
	}
	for (int i = 0; i < ei.size(); i++) {
		docasneY = ei[i][1].y() - 1;
		ei[i][1].setY(docasneY);
	}
	yMin = ei[0][0].y();
	yMax = ei[ei.size() - 1][1].y();
	for (int i = 0; i < ei.size(); i++) {
		if (ei[i][0].y() > yMax) {
			yMax = ei[i][0].y();
		}
	}
	for (int i = 0; i < ei.size(); i++) {
		if (ei[i][1].y() > yMax) {
			yMax = ei[i][1].y();
		}
	}
	th.resize(yMax - yMin + 1);
	for (int i = 0; i < ei.size(); i++) {
		y = ei[i][0].y() - yMin;
		delta = ei[i][1].y() - ei[i][0].y();
		if (m[i] != 0) {
			th[y].append({ delta,(float)ei[i][0].x(),1 / (float)m[i] });
		}
		else {
			th[y].append({ delta,(float)ei[i][0].x(),0 });
		}
	}
	y = yMin;
	for (int i = 0; i < th.size(); i++) {
		if (th[i].size() > 0) {
			for (int k = 0; k <= th[i].size() / 2; k += 3) {
				zah.append({ th[i][k],th[i][k + 1],th[i][k + 2] });
			}
		}
		std::sort(zah.begin(), zah.end(), compare4);
		for (int j = 0; j < zah.size(); j += 2) {
			if (j + 1 < zah.size() && (int)(zah[j][1] + 0.5) != (int)(zah[j + 1][1] + 0.5)) {
				a[0].setX((int)(zah[j][1] + 0.5));
				a[0].setY(y);
				a[1].setX((int)(zah[j + 1][1] + 0.5));
				a[1].setY(y);
				docasne[0].setX(a[0].x());
				docasne[0].setY(a[0].y());
				while (docasne[0].x() <= a[1].x()) {
					if (z_i > Z[docasne[0].x()][docasne[0].y()]) {
						Z[docasne[0].x()][docasne[0].y()] = z_i;
						setPixel(docasne[0].x(), docasne[0].y(), color);
					}
					docasne[0].setX(docasne[0].x() + 1);
				}

			}
		}
		for (int j = 0; j < zah.size(); j++) {
			if (zah[j][0] == 0) {
				zah.removeAt(j);
				j--;
			}
		}
		for (int j = 0; j < zah.size(); j++) {
			docasneY = zah[j][0] - 1;
			zah[j][0] = docasneY;
			docasneX = zah[j][1] + zah[j][2];
			zah[j][1] = docasneX;
		}
		y++;
	}
}

