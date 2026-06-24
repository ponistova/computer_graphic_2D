#include "ImageViewer.h"

ImageViewer::ImageViewer(QWidget* parent)
	: QMainWindow(parent), ui(new Ui::ImageViewerClass)
{
	ui->setupUi(this);
	vW = new ViewerWidget(QSize(500, 500));
	ui->scrollArea->setWidget(vW);

	ui->scrollArea->setBackgroundRole(QPalette::Dark);
	ui->scrollArea->setWidgetResizable(true);
	ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
	ui->scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

	vW->setObjectName("ViewerWidget");
	vW->installEventFilter(this);

	globalColor = Qt::blue;
	QString style_sheet = QString("background-color: #%1;").arg(globalColor.rgba(), 0, 16);
	ui->pushButtonSetColor->setStyleSheet(style_sheet);


	globalColorEdge = Qt::black;
	QString style_sheet1 = QString("background-color: #%1;").arg(globalColorEdge.rgba(), 0, 16);
	ui->pushButtonEdgeColor->setStyleSheet(style_sheet1);

	vW->Z.resize(500);
	for (int i = 0; i < 500; i++) {
		vW->Z[i].resize(500);
	}
	for (int i = 0; i < 500; i++) {
		for (int j = 0; j < vW->Z[i].size(); j++) {
			vW->Z[i][j] = -DBL_MAX;
		}
	}
	colorInfo.resize(0);
	vW->setMove(false);
	vW->setNewImage(false);
	vW->setError(false);
}

// Event filters
bool ImageViewer::eventFilter(QObject* obj, QEvent* event)
{
	if (obj->objectName() == "ViewerWidget") {
		return ViewerWidgetEventFilter(obj, event);
	}
	return false;
}

//ViewerWidget Events
bool ImageViewer::ViewerWidgetEventFilter(QObject* obj, QEvent* event)
{
	ViewerWidget* w = static_cast<ViewerWidget*>(obj);

	if (!w) {
		return false;
	}

	if (event->type() == QEvent::MouseButtonPress) {
		ViewerWidgetMouseButtonPress(w, event);
	}
	else if (event->type() == QEvent::MouseButtonRelease) {
		ViewerWidgetMouseButtonRelease(w, event);
	}
	else if (event->type() == QEvent::MouseMove) {
		ViewerWidgetMouseMove(w, event);
	}
	else if (event->type() == QEvent::Leave) {
		ViewerWidgetLeave(w, event);
	}
	else if (event->type() == QEvent::Enter) {
		ViewerWidgetEnter(w, event);
	}
	else if (event->type() == QEvent::Wheel) {
		ViewerWidgetWheel(w, event);
	}

	return QObject::eventFilter(obj, event);
}
void ImageViewer::ViewerWidgetMouseButtonPress(ViewerWidget* w, QEvent* event)
{
	QMouseEvent* e = static_cast<QMouseEvent*>(event);
	int valueObject;
	if (e->button() == Qt::LeftButton && w->getNewImage() == false) {
		w->setMove(false);
		if (ui->comboBox->currentIndex() == 0) {
			if (p.length() < 2) {
				if (w->getDrawLineActivated()) {
					w->drawLine(w->getDrawLineBegin(), e->pos(), globalColorEdge,ui->comboBoxLineAlg->currentIndex());
					p.append(w->getDrawLineBegin());
					p.append(e->pos());
					w->setDrawLineActivated(false);
				}
				else {
					w->setDrawLineBegin(e->pos());
					w->setDrawLineActivated(true);
					w->setPixel(e->pos().x(), e->pos().y(), globalColorEdge);
					w->update();
				}
			}
		}
		if (ui->comboBox->currentIndex() == 1) {
			if (p.length() < 2) {
				if (w->getDrawLineActivated()) {
					p.append(w->getDrawLineBegin());
					p.append(e->pos());
					w->setDrawLineActivated(false);
				}
				else {
					w->setDrawLineBegin(e->pos());
					w->setDrawLineActivated(true);
					w->setPixel(e->pos().x(), e->pos().y(), globalColorEdge);
					w->update();
				}
			}
		}

		if (ui->comboBox->currentIndex() == 2) {
			if (w->getDrawLineActivated()) {
				if (p.length() == 0) {
					p.append(w->getDrawLineBegin());
					w->drawPolygon(p, globalColorEdge, ui->comboBoxLineAlg->currentIndex());
					p.append(e->pos());
					w->drawPolygon(p, globalColorEdge, ui->comboBoxLineAlg->currentIndex());
					w->setDrawLineActivated(false);
				}
				else {
					e->pos().setX(w->getDrawLineBegin().x());
					e->pos().setY(w->getDrawLineBegin().y());
					w->setDrawLineBegin(p.at(p.length() - 1));
					p.append(e->pos());
					w->drawPolygon(p, globalColorEdge, ui->comboBoxLineAlg->currentIndex());
					w->setDrawLineActivated(false);
				}

			}
			else {
				if (p.length() > 0) {
					e->pos().setX(w->getDrawLineBegin().x());
					e->pos().setY(w->getDrawLineBegin().y());
					w->setDrawLineBegin(p.at(p.length() - 1));
					p.append(e->pos());
					w->drawPolygon(p, globalColorEdge, ui->comboBoxLineAlg->currentIndex());
					w->setDrawLineActivated(false);
				}

				w->setDrawLineBegin(e->pos());
				w->setDrawLineActivated(true);
				w->setPixel(e->pos().x(), e->pos().y(), globalColorEdge);
				w->update();
			}
		}
		if (ui->comboBox->currentIndex() == 3) {
			if (w->getDrawLineActivated()) {
				if (p.length() == 0) {
					p.append(w->getDrawLineBegin());
					w->setPixel(w->getDrawLineBegin().x(), w->getDrawLineBegin().y(), globalColorEdge);
					p.append(e->pos());
					w->setPixel(e->pos().x(), e->pos().y(), globalColorEdge);
					w->setDrawLineActivated(false);
				}
				else {
					e->pos().setX(w->getDrawLineBegin().x());
					e->pos().setY(w->getDrawLineBegin().y());
					w->setPixel(e->pos().x(), e->pos().y(), globalColorEdge);
					w->setDrawLineBegin(p.at(p.length() - 1));
					p.append(e->pos());
					w->setDrawLineActivated(false);
				}

			}
			else {
				if (p.length() > 0) {
					e->pos().setX(w->getDrawLineBegin().x());
					e->pos().setY(w->getDrawLineBegin().y());
					w->setDrawLineBegin(p.at(p.length() - 1));
					p.append(e->pos());
					w->setPixel(e->pos().x(), e->pos().y(), globalColorEdge);
					w->setDrawLineActivated(false);
				}

				w->setDrawLineBegin(e->pos());
				w->setDrawLineActivated(true);
				w->setPixel(e->pos().x(), e->pos().y(), globalColorEdge);
				//p.append(e->pos());
				w->update();
			}


		}
		if (ui->comboBox->currentIndex() == 4) {
			if (p.length() < 2) {
				if (w->getDrawLineActivated()) {
					p.append(w->getDrawLineBegin());
					p.append(e->pos());
					w->setDrawLineActivated(false);
				}
				else {
					w->setDrawLineBegin(e->pos());
					w->setDrawLineActivated(true);
					w->setPixel(e->pos().x(), e->pos().y(), globalColorEdge);
					w->update();
				}
			}

		}
		vW->setMove(false);
	}

	else if (e->button() == Qt::RightButton) {
		if (p.length() > 0 && ui->comboBox->currentIndex() == 4) {
			text.append("Circle");
			w->drawCircle(p, globalColorEdge);
			w->setNewImage(true);
			valueObject = 4;
			w->setDrawLineActivated(false);
			w->update();

		}
		else if (p.length() > 0 && ui->comboBox->currentIndex() == 1) {
			w->drawQuadrangle(p, globalColorEdge, ui->comboBoxLineAlg->currentIndex());
			text.append("Quadrangle");
			w->setNewImage(true);
			p.append({ p[0].x(), p[1].y() });
			p.append({ p[1].x(), p[0].y() });
			QPoint docasne;
			docasne.setX(p[1].x());
			docasne.setY(p[1].y());
			p[1].setX(p[2].x());
			p[1].setY(p[2].y());
			p[2].setX(docasne.x());
			p[2].setY(docasne.y());
			valueObject = 1;
			w->setDrawLineActivated(false);
			w->update();
		}
		else if (ui->comboBox->currentIndex() == 3) {
			
			if (ui->comboBox_2->currentIndex() == 0) {
				valueObject = 31;
			}
			else if (ui->comboBox_2->currentIndex() == 1) {
				valueObject = 32;
			}
			else {
				valueObject = 33;
			}
		}
		else if (p.length() > 0 && ui->comboBox->currentIndex() == 2) {
			w->drawLine(p.at(p.length() - 1), p.at(0), globalColorEdge, ui->comboBoxLineAlg->currentIndex());
			text.append("Polygone");
			w->setNewImage(true);
			e->pos().setX(p.at(0).x());
			e->pos().setY(p.at(0).y());
			w->setDrawLineBegin(p.at(0));
			w->setDrawLineActivated(false);
			valueObject = 2;
			w->update();
		}
		else if (ui->comboBox->currentIndex() == 0) {
			valueObject = 0;
			text.append("Line");
			w->setDrawLineActivated(false);
		}



		P.append(p);
		colorInfo.resize(colorInfo.size() + 1);
		colorInfo[P.size() - 1].indexColor = false;
		colorInfo[P.size() - 1].colorColor = globalColor;
		colorInfo[P.size() - 1].object = valueObject;
		colorInfo[P.size() - 1].coloredEdges = globalColorEdge;

		if (ui->comboBox->currentIndex() == 3) {
			if (ui->comboBox_2->currentIndex() == 0) {
				valueObject = 31;
				hermit(p);
				w->setDrawLineActivated(false);
			}
			else if (ui->comboBox_2->currentIndex() == 1) {
				valueObject = 32;
				bezier(p);
				w->setDrawLineActivated(false);
			}
			else {
				valueObject = 33;
				coonsov(p);
				w->setDrawLineActivated(false);
			}
			if (vW->getError() == true) {
				/*text.append("");
				text.removeLast();*/
				colorInfo.resize(colorInfo.size() - 1);
				P.resize(P.size() - 1);
			}
			else {
				text.append("Curve");
			}
		}
	

		QString docasneText;
		docasneText = text.join("\n");
		ui->textEdit->setText(docasneText);

		while (p.size() > 0) {
			p.removeLast();
		}
		w->setMove(false);
		w->setNewImage(false);
		w->update();
	}
	else if (e->button() == Qt::LeftButton && w->getNewImage() == true){
		w->setMove(true);
		if (w->getDrawLineActivated()) {
			//movePoint.append(w->getDrawLineBegin());
			//w->setMove(true);
			w->setDrawLineActivated(false);
		}
		else {
			w->setDrawLineBegin(e->pos());
			movePoint.append(w->getDrawLineBegin());
			w->setDrawLineActivated(true);
			w->setPixel(e->pos().x(), e->pos().y(), globalColorEdge);
			w->setMove(false);
			w->update();
		}
	}

}




void ImageViewer::ViewerWidgetMouseButtonRelease(ViewerWidget* w, QEvent* event)
{
	QMouseEvent* e = static_cast<QMouseEvent*>(event);

}


void ImageViewer::ViewerWidgetMouseMove(ViewerWidget* w, QEvent* event)
{
	QMouseEvent* e = static_cast<QMouseEvent*>(event);
	
	if (/*e->button() == Qt::LeftButton &&*/  w->getMove() == true) {
		layers = ui->spinBox->value();
		if (w->getMove() == true && movePoint.length() == 1) {
			movePoint.append(e->pos());
		}
		if (movePoint.length() == 2) {
			float x1, y1;
			vectorP.setX(movePoint[1].x() - movePoint[0].x());
			vectorP.setY(movePoint[1].y() - movePoint[0].y());
			if (P[layers].length() > 0) {
				for (int i = 0; i < P[layers].length(); i++) {
					x1 = P[layers][i].x() + vectorP.x();
					y1 = P[layers][i].y() + vectorP.y();
					P[layers][i].setX(x1);
					P[layers][i].setY(y1);
				}
				if (P[layers].size() == 2) {
					lineTrimming(P, globalColorEdge, layers);
				}
				w->clear();
				trimming(P, globalColor, ui->comboBoxLineAlg->currentIndex());
				movePoint[0].setX(movePoint[1].x());
				movePoint[0].setY(movePoint[1].y());
				movePoint.remove(1);
				w->setMove(true);
			}
		}
	}


}

void ImageViewer::ViewerWidgetLeave(ViewerWidget* w, QEvent* event)
{
}
void ImageViewer::ViewerWidgetEnter(ViewerWidget* w, QEvent* event)
{
}
void ImageViewer::ViewerWidgetWheel(ViewerWidget* w, QEvent* event)
{
	QWheelEvent* wheelEvent = static_cast<QWheelEvent*>(event);
}

//ImageViewer Events
void ImageViewer::closeEvent(QCloseEvent* event)
{
	if (QMessageBox::Yes == QMessageBox::question(this, "Close Confirmation", "Are you sure you want to exit?", QMessageBox::Yes | QMessageBox::No))
	{
		event->accept();
	}
	else {
		event->ignore();
	}
}

//Image functions
bool ImageViewer::openImage(QString filename)
{
	QImage loadedImg(filename);
	if (!loadedImg.isNull()) {
		return vW->setImage(loadedImg);
	}
	return false;
}
bool ImageViewer::saveImage(QString filename)
{
	QFileInfo fi(filename);
	QString extension = fi.completeSuffix();

	QImage* img = vW->getImage();
	return img->save(filename, extension.toStdString().c_str());
}

//Slots
void ImageViewer::on_actionOpen_triggered()
{
	QString folder = settings.value("folder_img_load_path", "").toString();

	QString fileFilter = "Image data (*.bmp *.gif *.jpg *.jpeg *.png *.pbm *.pgm *.ppm .*xbm .* xpm);;All files (*)";
	QString fileName = QFileDialog::getOpenFileName(this, "Load image", folder, fileFilter);
	if (fileName.isEmpty()) { return; }

	QFileInfo fi(fileName);
	settings.setValue("folder_img_load_path", fi.absoluteDir().absolutePath());

	if (!openImage(fileName)) {
		msgBox.setText("Unable to open image.");
		msgBox.setIcon(QMessageBox::Warning);
		msgBox.exec();
	}
}
void ImageViewer::on_actionSave_as_triggered()
{
	QString folder = settings.value("folder_img_save_path", "").toString();

	QString fileFilter = "Image data (*.bmp *.gif *.jpg *.jpeg *.png *.pbm *.pgm *.ppm .*xbm .* xpm);;All files (*)";
	QString fileName = QFileDialog::getSaveFileName(this, "Save image", folder, fileFilter);
	if (!fileName.isEmpty()) {
		QFileInfo fi(fileName);
		settings.setValue("folder_img_save_path", fi.absoluteDir().absolutePath());

		if (!saveImage(fileName)) {
			msgBox.setText("Unable to save image.");
			msgBox.setIcon(QMessageBox::Warning);
		}
		else {
			msgBox.setText(QString("File %1 saved.").arg(fileName));
			msgBox.setIcon(QMessageBox::Information);
		}
		msgBox.exec();
	}
}



//ulozenie dat
void ImageViewer::on_actionSave_data_triggered() {
	QString f = "data.txt";
	QFile file = f;
	if (!file.open(QIODevice::WriteOnly)) {
		QMessageBox::information(0, "error", file.errorString());
		qDebug() << " zatvoreny" << "\n";
	}
	if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
		qDebug() << " otvoretny" << "\n";
	}
	

	QTextStream out(&file);
	for (int i = 0; i < P.size(); i++) {
		for (int j = 0; j < P[i].size(); j++) {
			out << P[i][j].x() << " " << P[i][j].y() << "\n";
		}
		out << colorInfo[i].object << "\n";
		out << colorInfo[i].indexColor << "\n";
		out << colorInfo[i].coloredEdges.red() << " " << colorInfo[i].coloredEdges.green() << " " << colorInfo[i].coloredEdges.blue() << "\n";
		out << colorInfo[i].colorColor.red() << " " << colorInfo[i].colorColor.green() << " " << colorInfo[i].colorColor.blue() << "\n";
	}
	out << "\n";
	file.close();
}

//nacitanie dat
void ImageViewer::on_actionOpen_data_triggered() {
	QFile file("data.txt");
	if (!file.open(QIODevice::ReadOnly)) {
		QMessageBox::information(0, "error", file.errorString());
		qDebug() << " zatvoreny\n";
	}
	if (file.open(QIODevice::ReadOnly)) {
		qDebug() << "otvoreny\n";
	}
	QTextStream in(&file);
	QString line = in.readLine();
	int i = 0;
	int ii = 0;
	QStringList listLine;
	listLine = line.split(" ");
	while (line.size() > 0) {
		P.resize(ii + 1);
		colorInfo.resize(ii + 1);
		while (listLine.size() == 2) {
			P[P.size() - 1].resize(i + 1);
			P[P.size() - 1][i].setX(listLine[0].toInt());
			P[P.size() - 1][i].setY(listLine[1].toInt());
			listLine = in.readLine().split(" ");
			i++;
		}
		i = 0;
		line = listLine.join(" ");
		colorInfo[P.size() - 1].object = line.toInt();
		colorInfo[P.size() - 1].indexColor = in.readLine().toInt();
		listLine = in.readLine().split(" ");
		colorInfo[P.size() - 1].coloredEdges.setRed(listLine[0].toInt());
		colorInfo[P.size() - 1].coloredEdges.setGreen(listLine[1].toInt());
		colorInfo[P.size() - 1].coloredEdges.setBlue(listLine[2].toInt());
		listLine = in.readLine().split(" ");
		colorInfo[P.size() - 1].colorColor.setRed(listLine[0].toInt());
		colorInfo[P.size() - 1].colorColor.setGreen(listLine[1].toInt());
		colorInfo[P.size() - 1].colorColor.setBlue(listLine[2].toInt());
		ii++;
		line = in.readLine();
		listLine = line.split(" ");
	}
	file.close();
	vW->setMove(false);
	vW->setNewImage(false);
	vW->setError(false);
	drawAll(P);
}

void ImageViewer::on_actionClear_triggered()
{
	vW->clear();
}
void ImageViewer::on_actionExit_triggered()
{
	this->close();
}

void ImageViewer::on_pushButtonSetColor_clicked()
{
	QColor newColor = QColorDialog::getColor(globalColor, this);
	if (newColor.isValid()) {
		QString style_sheet = QString("background-color: #%1;").arg(newColor.rgba(), 0, 16);
		ui->pushButtonSetColor->setStyleSheet(style_sheet);
		globalColor = newColor;
	}
}

//zmena farby hrany
void ImageViewer::on_pushButtonEdgeColor_clicked()
{
	QColor newColor = QColorDialog::getColor(globalColorEdge, this);
	if (newColor.isValid()) {
		QString style_sheet = QString("background-color: #%1;").arg(newColor.rgba(), 0, 16);
		ui->pushButtonEdgeColor->setStyleSheet(style_sheet);
		globalColorEdge = newColor;
	}
}


//krivky
void ImageViewer::hermit(QVector <QPoint> p) {
	QColor colorIs;
	if (colorInfo.size() > 0) {
		for (int i = 0; i < colorInfo.size(); i++) {
			if (colorInfo[i].object == 31) {
				layers = i;
			}
		}
		colorIs = colorInfo[layers].coloredEdges;
	}
	else {
		layers = ui->spinBox->value();
		colorIs = globalColorEdge;
	}

	if (p.length() < 2) {
		msgBox.setText("Bodov musi byt aspon 2.");
		msgBox.setIcon(QMessageBox::Warning);
		msgBox.exec();
		while (p.length() != 0) {
			p.removeLast();
		}
		vW->setError(true);
	}
	else {
		vW->setError(false);
		float angle1 = ui->doubleSpinBox->value();
		float angle = angle1 * 3.14 / 180;
		float x1, y1;
		QVector <QPoint> nC;
		QVector <QPoint> q;
		q.resize(2);
		nC.resize(p.length());
		QVector <QPoint> central;
		central.resize(p.length());
		for (int i = 0; i < p.length(); i++) {
			central[i].setX(p[i].x());
			central[i].setY(p[i].y());
		}
		for (int i = 0; i < p.length(); i++) {
			nC[i].setX(p[i].x());
			nC[i].setY(p[i].y() + 150);
		}
		if (angle > 0) {
			for (int i = 0; i < p.length(); i++) {
				x1 = (nC[i].x() - central[i].x()) * cos(angle) - (nC[i].y() - central[i].y()) * sin(angle) + central[i].x();
				y1 = (nC[i].x() - central[i].x()) * sin(angle) + (nC[i].y() - central[i].y()) * cos(angle) + central[i].y();
				nC[i].setX(x1);
				nC[i].setY(y1);
			}
		}
		else {
			for (int i = 0; i < p.length(); i++) {
				x1 = (nC[i].x() - central[i].x()) * cos(fabs(angle)) + (nC[i].y() - central[i].y()) * sin(fabs(angle)) + central[i].x();
				y1 = -(nC[i].x() - central[i].x()) * sin(fabs(angle)) + (nC[i].y() - central[i].y()) * cos(fabs(angle)) + central[i].y();
				nC[i].setX(x1);
				nC[i].setY(y1);
			}
		}

		for (int i = 0; i < p.length(); i++) {
			nC[i].setX(p[i].x());
			nC[i].setY(p[i].y() + 150);
			vW->drawLine(p[i], nC[i], colorIs, ui->comboBoxLineAlg->currentIndex());
		}
		float deltaT = 0.05, t;

		for (int i = 1; i < p.length(); i++) {
			q[0].setX((int)p[i - 1].x() + 0.5);
			q[0].setY((int)p[i - 1].y() + 0.5);
			t = deltaT;
			while (t < 1) {
				q[1].setX((int)p[i - 1].x() * (2 * (pow(t, 3)) - 3 * (pow(t, 2)) + 1) + p[i].x() * (-2 * (pow(t, 3)) + 3 * (pow(t, 2))) + nC[i - 1].x() * (pow(t, 3) - 2 * (pow(t, 2)) + t) + nC[i].x() * (pow(t, 3) - pow(t, 2)) + 0.5);
				q[1].setY((int)p[i - 1].y() * (2 * (pow(t, 3)) - 3 * (pow(t, 2)) + 1) + p[i].y() * (-2 * (pow(t, 3)) + 3 * (pow(t, 2))) + nC[i - 1].y() * (pow(t, 3) - 2 * (pow(t, 2)) + t) + nC[i].y() * (pow(t, 3) - pow(t, 2)) + 0.5);
				vW->drawLine(q[0], q[1], colorIs, ui->comboBoxLineAlg->currentIndex());
				q[0].setX(q[1].x());
				q[0].setY(q[1].y());
				t += deltaT;
			}
			vW->drawLine(q[0], p[i], colorIs, ui->comboBoxLineAlg->currentIndex());
		}
	}
}


void ImageViewer::bezier(QVector <QPoint> p) {
	QColor colorIs;
	if (colorInfo.size() > 0) {
		for (int i = 0; i < colorInfo.size(); i++) {
			if (colorInfo[i].object == 32) {
				layers = i;
			}
		}
		colorIs = colorInfo[layers].coloredEdges;
	}
	else {
		layers = ui->spinBox->value();
		colorIs = globalColorEdge;
	}
	QVector <QVector<QPoint>> a;
	QVector <QPoint> q;
	q.resize(2);
	float deltaT, t;
	if (p.length() < 2) {
		msgBox.setText("Bodov musi byt aspon 2.");
		msgBox.setIcon(QMessageBox::Warning);
		msgBox.exec();
		while (p.length() != 0) {
			p.removeLast();
		}
	}
	else {
		a.resize(p.length());
		for (int i = 0; i < p.length(); i++) {
			a[i].resize(p.length() - i);
		}
		for (int i = 0; i < p.length(); i++) {
			a[0][i] = p[i];
		}
		deltaT = 0.05;
		t = deltaT;
		q[0].setX(p[0].x());
		q[0].setY(p[0].y());
		while (t < 1) {
			for (int i = 1; i < p.length(); i++) {
				for (int j = 0; j < a[i].length(); j++) {
					a[i][j].setX((1 - t) * a[i - 1][j].x() + t * a[i - 1][j + 1].x());
					a[i][j].setY((1 - t) * a[i - 1][j].y() + t * a[i - 1][j + 1].y());
		
				}
			}
			q[1].setX(a[p.length() - 1][0].x());
			q[1].setY(a[p.length() - 1][0].y());
			vW->drawLine(q[0], q[1], colorIs, ui->comboBoxLineAlg->currentIndex());
			q[0].setX(q[1].x());
			q[0].setY(q[1].y());
			t += deltaT;
		}
		vW->drawLine(q[0], p[p.length() - 1], colorIs, ui->comboBoxLineAlg->currentIndex());

	}
}


void ImageViewer::coonsov(QVector <QPoint> p) {

	QColor colorIs;
	if (colorInfo.size() > 0) {
		for (int i = 0; i < colorInfo.size(); i++) {
			if (colorInfo[i].object == 33) {
				layers = i;
			}
		}
		colorIs = colorInfo[layers].coloredEdges;
	}
	else {
		layers = ui->spinBox->value();
		colorIs = globalColorEdge;
	}
	if (p.length() < 4) {
		msgBox.setText("Bodov musi byt aspon 4.");
		msgBox.setIcon(QMessageBox::Warning);
		msgBox.exec();
		while (p.length() != 0) {
			p.removeLast();
		}
		vW->setError(true);
	}
	else {
		vW->setError(false);
		float deltaT = 0.05, t;
		QVector <QPoint> q;
		q.resize(2);
		for (int i = 3; i < p.length(); i++) {
			t = 0;
			q[0].setX((int)0.5 + (p[i - 3].x() / (float)6) + (p[i - 2].x() * (2 / (float)3)) + (p[i - 1].x() * (1 / (float)6)));
			q[0].setY((int)0.5 + (p[i - 3].y() / (float)6) + (p[i - 2].y() * (2 / (float)3)) + (p[i - 1].y() * (1 / (float)6)));
			while (t < 1) {
				t += deltaT;
				q[1].setX((int)0.5 + (p[i - 3].x() * (-pow(t, 3) / (float)6 + pow(t, 2) / (float)2 - t / 2 + 1 / (float)6) + (p[i - 2].x() * (pow(t, 3) / (float)2 - pow(t, 2) + 2 / (float)3)) + (p[i - 1].x() * (-pow(t, 3) / (float)2 + pow(t, 2) / (float)2 + t / (float)2 + 1 / (float)6)) + (p[i].x() * pow(t, 3) / (float)6)));
				q[1].setY((int)0.5 + (p[i - 3].y() * (-pow(t, 3) / (float)6 + pow(t, 2) / (float)2 - t / 2 + 1 / (float)6) + (p[i - 2].y() * (pow(t, 3) / (float)2 - pow(t, 2) + 2 / (float)3)) + (p[i - 1].y() * (-pow(t, 3) / (float)2 + pow(t, 2) / (float)2 + t / (float)2 + 1 / (float)6)) + (p[i].y() * pow(t, 3) / (float)6)));
				vW->drawLine(q[0], q[1], globalColorEdge, ui->comboBoxLineAlg->currentIndex());
				q[0].setX(q[1].x());
				q[0].setY(q[1].y());
			}
		}
	}
}


//vyfarbenie
void ImageViewer::on_pushButton_2_clicked() {
	QColor color = ui->pushButtonSetColor->colorCount();
	vW->clear();
	layers = ui->spinBox->value();
	colorInfo[layers].indexColor = true;
	colorInfo[layers].colorColor = globalColor;
	//drawAll(P);
	trimming(P, globalColorEdge, ui->comboBoxLineAlg->currentIndex());
}


//zmena farby hrany
void ImageViewer::on_pushButton_8_clicked() {
	vW->clear();
	layers = ui->spinBox->value();
	colorInfo[layers].coloredEdges = globalColorEdge;
	//drawAll(P);
	trimming(P, globalColorEdge, ui->comboBoxLineAlg->currentIndex());
}

//skalovanie
void ImageViewer::on_pushButton_6_clicked() {
	float dx = ui->doubleSpinBox_2->value(), dy = ui->doubleSpinBox_3->value(), x1, y1, x0, y0, x, y;
	layers = ui->spinBox->value();
	x0 = P[layers][0].x();
	y0 = P[layers][0].y();
	for (int i = 0; i < P[layers].length(); i++) {
		x1 = P[layers][i].x() - x0;
		y1 = P[layers][i].y() - y0;
		P[layers][i].setX(x1 * dx + x0);
		P[layers][i].setY(y1 * dy + y0);
	}
	trimming(P, globalColorEdge, ui->comboBoxLineAlg->currentIndex());
}


//otocenie
void ImageViewer::on_pushButton_clicked() {
	float angle1 = ui->doubleSpinBox->value();
	layers = ui->spinBox->value();
	float angle = angle1 * 3.14 / 180;
	float x1, y1;
	QPoint central;
	central.setX(P[layers][0].x());
	central.setY(P[layers][0].y());
	vW->clear();
	if (angle > 0) {
		for (int i = 1; i < P[layers].length(); i++) {
			x1 = (P[layers][i].x() - central.x()) * cos(angle) - (P[layers][i].y() - central.y()) * sin(angle) + central.x();
			y1 = (P[layers][i].x() - central.x()) * sin(angle) + (P[layers][i].y() - central.y()) * cos(angle) + central.y();
			P[layers][i].setX(x1);
			P[layers][i].setY(y1);
		}
	}
	else {
		for (int i = 1; i < P[layers].length(); i++) {
			x1 = (P[layers][i].x() - central.x()) * cos(fabs(angle)) + (P[layers][i].y() - central.y()) * sin(fabs(angle)) + central.x();
			y1 = -(P[layers][i].x() - central.x()) * sin(fabs(angle)) + (P[layers][i].y() - central.y()) * cos(fabs(angle)) + central.y();
			P[layers][i].setX(x1);
			P[layers][i].setY(y1);
		}
	}
	trimming(P, globalColorEdge, ui->comboBoxLineAlg->currentIndex());
}

//prekreslenie celeho objektu + napisanie vektoru text objektorv
void ImageViewer::drawAll(QVector <QVector<QPoint>> P) {
	for (int i = 0; i < 500; i++) {
		for (int j = 0; j < vW->Z[i].size(); j++) {
			vW->Z[i][j] = -DBL_MAX;
		}
	}

	ui->textEdit->setText("");
	for (int i = 0; i < P.size(); i++) {
		if (colorInfo[i].indexColor == true) {
			if (P[i].size() == 4 && colorInfo[i].object == 1) {
				QVector <QVector<QPoint>> triangel;
				triangel.resize(2);
				for (int j = 0; j < 3; j++) {
					triangel[0].append(P[i][j]);
				}
				vW->ScanLineTriangel(triangel[0], colorInfo[i].colorColor, i);
				triangel[1].append(P[i][0]);
				for (int j = 2; j < 4; j++) {
					triangel[1].append(P[i][j]);
				}
				vW->ScanLineTriangel(triangel[1], colorInfo[i].colorColor, i);
				while (triangel[0].size() > 0) {
					triangel[0].removeLast();
				}
				while (triangel[1].size() > 0) {
					triangel[1].removeLast();
				}
			}
			else {
				vW->ScanLine(P[i], colorInfo[i].colorColor, i);
			}
		}

		if (colorInfo[i].object == 2) {
			vW->drawPolygonNew(P[i], colorInfo[i].coloredEdges, ui->comboBoxLineAlg->currentIndex());
		}
		else if (colorInfo[i].object == 0 || colorInfo[i].object == 4) {
			if (colorInfo[i].object == 4) {
				vW->drawCircle(P[i], colorInfo[i].coloredEdges);
			}
			else {
				vW->drawLine(P[i][0], P[i][1], colorInfo[i].coloredEdges, ui->comboBoxLineAlg->currentIndex());
			}

		}
		else if (colorInfo[i].object ==2) {
			vW->drawPolygonNew(P[i], colorInfo[i].coloredEdges, ui->comboBoxLineAlg->currentIndex());
		}
		else{
			if (colorInfo[i].object == 32) {
				bezier(P[i]);
			}
			else if (colorInfo[i].object == 31) {
				hermit(P[i]);
			}
			else if (colorInfo[i].object == 33) {
				coonsov(P[i]);
			}
			else {
				vW->drawPolygonNew(P[i], colorInfo[i].coloredEdges, ui->comboBoxLineAlg->currentIndex());
			}
		}
	}
	while (text.size() > 0) {
		text.removeLast();
	}
	for (int i = 0; i < colorInfo.size(); i++) {
		if (colorInfo[i].object == 0) {
			text.append("Line");
		}
		else if (colorInfo[i].object == 1) {
			text.append("Quadrangle");
		}
		else if (colorInfo[i].object == 2) {
			text.append("Polygone");
		}
		else if (colorInfo[i].object == 3) {
			text.append("Curve");
		}
		else if (colorInfo[i].object == 4) {
			text.append("Circle");
		}
	}

	QString docasneText = text.join("\n");
	ui->textEdit->setText(docasneText);

}

//orezanie
void ImageViewer::trimming(QVector <QVector<QPoint>> P, QColor color, int algType) {
	QVector <QPoint> E = { {0,0},{499,0} ,{499,499},{0,499} };
	QVector <QPoint> v;
	int docasneX;
	QVector <QVector<QPoint>> newP;
	newP.resize(P.size());
	for (int i = 0; i < P.size(); i++) {
		newP[i].resize(P[i].size());
	}
	for (int index = 0; index < P.size(); index++) {
		for (int i = 0; i < P[index].length(); i++) {
			v.append(P[index][i]);
		}
		for (int i = 0; i < P[index].size(); i++) {
			for (int j = 0; j < 4; j++) {
				v = vW->LeftSideTrimming(v, E[j].x(), color, algType);
				for (int i = 0; i < v.length(); i++) {
					docasneX = v[i].x();
					v[i].setX(v[i].y());
					v[i].setY(-docasneX);
				}
				for (int i = 0; i < 4; i++) {
					docasneX = E[i].x();
					E[i].setX(E[i].y());
					E[i].setY(-docasneX);
				}
			}
		}
		newP[index].resize(v.size());
		for (int i = 0; i < v.size(); i++) {
			newP[index][i].setX(v[i].x());
			newP[index][i].setY(v[i].y());
		}
		while (v.size() > 0) {
			v.removeLast();
		}
	}
	vW->clear();
	for (int i = 0; i < 500; i++) {
		for (int j = 0; j < vW->Z[i].size(); j++) {
			vW->Z[i][j] = -DBL_MAX;
		}
	}
	
	drawAll(newP);
}

//orezanie priamky
void ImageViewer::lineTrimming(QVector <QVector<QPoint>> P, QColor color, int layers) {
	bool test;
	float t_l = 0, t_u = 1, x, y, t;
	QPoint d, w;
	d.setX(P[layers][1].x() - P[layers][0].x());
	d.setY(P[layers][1].y() - P[layers][0].y());
	QVector <QPoint> e;
	QVector <QPoint> n;
	QVector <QPoint> p_new;
	e.append({ 0,0 });
	e.append({ 499,0 });
	e.append({ 499,499 });
	e.append({ 0,499 });
	if (P[layers][0].x() > 0 && P[layers][0].x() < 499 && P[layers][0].y() > 0 && P[layers][0].y() < 499) {
		test = true;
	}
	else if (P[layers][1].x() > 0 && P[layers][1].x() < 499 && P[layers][1].y() > 0 && P[layers][1].y() < 499) {
		test = true;
	}
	else {
		test = false;
	}
	if (test == true) {
		n.append({ 0,250 });
		n.append({ 250,250 });
		n.append({ -250,-250 });
		n.append({ 0,-250 });
	}
	for (int i = 0; i < e.length(); i++) {
		w.setX(P[layers][0].x() - e[0].x());
		w.setY(P[layers][0].y() - e[0].y());
		if ((d.x() * n.at(i).x() + d.y() * n.at(i).y()) != 0) {
			t = -(w.x() * n.at(i).x() + w.y() * n.at(i).y()) / (d.x() * n.at(i).x() + d.y() * n.at(i).y());
			if ((d.x() * n.at(i).x() + d.y() * n.at(i).y()) > 0 && t <= 1) {
				if (t_l < t) {
					t_l = t;
				}
				else {
					t_l = t_l;
				}
			}
			else {
				if ((d.x() * n.at(i).x() + d.y() * n.at(i).y()) < 0 && t >= 0) {
					if (t < t_u) {
						t_u = t;
					}
					else {
						t_u = t_u;
					}
				}

			}
		}

	}
	if (t_l < t_u) {
		p_new.append(P[layers][0] + (P[layers][1] - P[layers][0]) * t_l);
		p_new.append(P[layers][0] + (P[layers][1] - P[layers][0]) * t_u);
		P[layers][0].setX(p_new[0].x());
		P[layers][0].setY(p_new[0].y());
		P[layers][1].setX(p_new[1].x());
		P[layers][1].setY(p_new[1].y());

	}

}


//zmena z-hodnoty
void ImageViewer::on_pushButton_7_clicked() {
	int oldLayer = ui->spinBox->value();
	int newLayer = ui->spinBox_2->value();
	QVector <colorInformation> docasne;
	docasne.resize(P.size());

	QVector <QVector<QPoint>> docasneBody;
	docasneBody.resize(P.size());
	for (int i = 0; i < P.size(); i++) {
		docasne[i].indexColor = colorInfo[i].indexColor;
		docasne[i].colorColor = colorInfo[i].colorColor;
		docasne[i].object = colorInfo[i].object;
		docasne[i].coloredEdges = colorInfo[i].coloredEdges;
		docasneBody[i].resize(P[i].size());
		for (int j = 0; j < P[i].size(); j++) {
			docasneBody[i][j].setX(P[i][j].x());
			docasneBody[i][j].setY(P[i][j].y());
		}
	}
	for (int i = 0; i < P.size(); i++) {
		while (P[i].size() > 0) {
			P[i].removeLast();
		}
	}
	P.removeLast();
	P.resize(docasne.size());
	if (oldLayer < newLayer) {
		for (int i = 0; i < oldLayer; i++) {
			colorInfo[i].indexColor = docasne[i].indexColor;
			colorInfo[i].colorColor = docasne[i].colorColor;
			colorInfo[i].object = docasne[i].object;
			colorInfo[i].coloredEdges = docasne[i].coloredEdges;
			P[i].resize(docasneBody[i].size());
			for (int j = 0; j < docasneBody[i].size(); j++) {
				P[i][j].setX(docasneBody[i][j].x());
				P[i][j].setY(docasneBody[i][j].y());
			}
		}
		for (int i = oldLayer; i < newLayer; i++) {
			if (i == newLayer - 1) {
				P[i].resize(docasneBody[newLayer].size());
				colorInfo[i].indexColor = docasne[newLayer].indexColor;
				colorInfo[i].colorColor = docasne[newLayer].colorColor;
				colorInfo[i].object = docasne[newLayer].object;
				colorInfo[i].coloredEdges = docasne[newLayer].coloredEdges;
				for (int j = 0; j < docasneBody[newLayer].size(); j++) {
					P[i][j].setX(docasneBody[newLayer][j].x());
					P[i][j].setY(docasneBody[newLayer][j].y());
				}
			}
			else {
				colorInfo[i].indexColor = docasne[i + 1].indexColor;
				colorInfo[i].colorColor = docasne[i + 1].colorColor;
				colorInfo[i].object = docasne[i + 1].object;
				colorInfo[i].coloredEdges = docasne[i + 1].coloredEdges;
				P[i].resize(docasneBody[i + 1].size());
				for (int j = 0; j < docasneBody[i + 1].size(); j++) {
					P[i][j].setX(docasneBody[i + 1][j].x());
					P[i][j].setY(docasneBody[i + 1][j].y());
				}
			}
		}
		colorInfo[newLayer].indexColor = docasne[oldLayer].indexColor;
		colorInfo[newLayer].colorColor = docasne[oldLayer].colorColor;
		colorInfo[newLayer].object = docasne[oldLayer].object;
		colorInfo[newLayer].coloredEdges = docasne[oldLayer].coloredEdges;
		P[newLayer].resize(docasneBody[oldLayer].size());
		for (int j = 0; j < docasneBody[oldLayer].size(); j++) {
			P[newLayer][j].setX(docasneBody[oldLayer][j].x());
			P[newLayer][j].setY(docasneBody[oldLayer][j].y());
		}
		for (int i = newLayer + 1; i < docasne.size(); i++) {
			colorInfo[i].indexColor = docasne[i].indexColor;
			colorInfo[i].colorColor = docasne[i].colorColor;
			colorInfo[i].object = docasne[i].object;
			colorInfo[i].coloredEdges = docasne[i].coloredEdges;
			P[i].resize(docasneBody[i].size());
			for (int j = 0; j < docasneBody[i].size(); j++) {
				P[i][j].setX(docasneBody[i][j].x());
				P[i][j].setY(docasneBody[i][j].y());
			}
		}

	}
	else {
		for (int i = 0; i < newLayer; i++) {
			colorInfo[i].indexColor = docasne[i].indexColor;
			colorInfo[i].colorColor = docasne[i].colorColor;
			colorInfo[i].object = docasne[i].object;
			colorInfo[i].coloredEdges = docasne[i].coloredEdges;
			P[i].resize(docasneBody[i].size());
			for (int j = 0; j < docasneBody[i].size(); j++) {
				P[i][j].setX(docasneBody[i][j].x());
				P[i][j].setY(docasneBody[i][j].y());
			}
		}
		colorInfo[newLayer].indexColor = docasne[oldLayer].indexColor;
		colorInfo[newLayer].colorColor = docasne[oldLayer].colorColor;
		colorInfo[newLayer].object = docasne[oldLayer].object;
		colorInfo[newLayer].coloredEdges = docasne[oldLayer].coloredEdges;
		P[newLayer].resize(docasneBody[oldLayer].size());
		for (int j = 0; j < docasneBody[oldLayer].size(); j++) {
			P[newLayer][j].setX(docasneBody[oldLayer][j].x());
			P[newLayer][j].setY(docasneBody[oldLayer][j].y());
		}
		for (int i = newLayer + 1; i <= oldLayer; i++) {
			colorInfo[i].indexColor = docasne[i - 1].indexColor;
			colorInfo[i].colorColor = docasne[i - 1].colorColor;
			colorInfo[i].object = docasne[i - 1].object;
			colorInfo[i].coloredEdges = docasne[i - 1].coloredEdges;
			P[i].resize(docasneBody[i - 1].size());
			for (int j = 0; j < docasneBody[i - 1].size(); j++) {
				P[i][j].setX(docasneBody[i - 1][j].x());
				P[i][j].setY(docasneBody[i - 1][j].y());
			}
		}
		for (int i = oldLayer + 1; i < docasne.size(); i++) {
			colorInfo[i].indexColor = docasne[i].indexColor;
			colorInfo[i].colorColor = docasne[i].colorColor;
			colorInfo[i].object = docasne[i].object;
			colorInfo[i].coloredEdges = docasne[i].coloredEdges;
			P[i].resize(docasneBody[i].size());
			for (int j = 0; j < docasneBody[i].size(); j++) {
				P[i][j].setX(docasneBody[i][j].x());
				P[i][j].setY(docasneBody[i][j].y());
			}
		}
	}
	for (int i = 0; i < docasne.size(); i++) {
		docasne.removeLast();
		while (docasneBody[i].size() > 0) {
			docasneBody[i].removeLast();
		}
	}
	docasne.removeLast();

	for (int i = 0; i < 500; i++) {
		for (int j = 0; j < vW->Z[i].size(); j++) {
			vW->Z[i][j] = -DBL_MAX;
		}
	}
	vW->clear();
	//drawAll(P);
	trimming(P, globalColorEdge, ui->comboBoxLineAlg->currentIndex());
}


