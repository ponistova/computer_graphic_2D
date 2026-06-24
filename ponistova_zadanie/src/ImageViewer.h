#pragma once

#include <QtWidgets/QMainWindow>
#include <QtWidgets>
#include "ui_ImageViewer.h"
#include "ViewerWidget.h"

//struct colorAndIndex{
//	bool indexColor;
//	QColor coloredColor;
//};

struct colorInformation {
	bool indexColor;
	QColor colorColor;
	QColor coloredEdges;
	int object;

};

class ImageViewer : public QMainWindow
{
	Q_OBJECT

public:
	ImageViewer(QWidget* parent = Q_NULLPTR);

private:
	Ui::ImageViewerClass* ui;
	ViewerWidget* vW;

	QColor globalColor;
	QColor globalColorEdge;
	//QColor newColor;
	QSettings settings;
	QVector <QVector<QPoint>> P;
	QVector <colorInformation> colorInfo;
	QVector <QPoint> p;
	QVector <QPoint> movePoint;
	QMessageBox msgBox;
	QPoint vectorP;
	int layers;
	QVector <QString> text;


	//Event filters
	bool eventFilter(QObject* obj, QEvent* event);

	//ViewerWidget Events
	bool ViewerWidgetEventFilter(QObject* obj, QEvent* event);
	void ViewerWidgetMouseButtonPress(ViewerWidget* w, QEvent* event);
	void ViewerWidgetMouseButtonRelease(ViewerWidget* w, QEvent* event);
	void ViewerWidgetMouseMove(ViewerWidget* w, QEvent* event);
	void ViewerWidgetLeave(ViewerWidget* w, QEvent* event);
	void ViewerWidgetEnter(ViewerWidget* w, QEvent* event);
	void ViewerWidgetWheel(ViewerWidget* w, QEvent* event);

	void drawAll(QVector <QVector<QPoint>> P);
	void trimming(QVector <QVector<QPoint>> P, QColor color, int algType);
	void lineTrimming(QVector <QVector<QPoint>> P, QColor color, int layers);
	//ImageViewer Events
	void closeEvent(QCloseEvent* event);

	//Image functions
	bool openImage(QString filename);
	bool saveImage(QString filename);

	void hermit(QVector <QPoint> p/*, int layer*/);
	void bezier(QVector <QPoint> p);
	void coonsov(QVector <QPoint> p/*, int layer*/);

	//void paintAll(QVector <QVector<QPoint>> p);

private slots:
	void on_actionOpen_triggered();
	void on_actionSave_as_triggered();
	void on_actionClear_triggered();
	void on_actionExit_triggered();

	void on_actionSave_data_triggered();
	void on_actionOpen_data_triggered();

	//otocit
	void on_pushButton_clicked();
	//vyplnit
	void on_pushButton_2_clicked();
	//skalovat
	void on_pushButton_6_clicked();
	//zmena vrztvy
	void on_pushButton_7_clicked();
	//zmena farby hrany
	void on_pushButton_8_clicked();
	//koniec kreslenia a zacatie posuvania
	void on_pushButton_4_clicked() {
		vW->setMove(true);
		vW->setNewImage(true);
		
	}
	//zase zacat kreslit
	void on_pushButton_5_clicked() {
		vW->setNewImage(false);
		vW->setMove(false);
		movePoint.removeLast();
	}
	
	
	

	//Tools slots
	void on_pushButtonSetColor_clicked();
	void on_pushButtonEdgeColor_clicked();
	//vycistit
	void on_pushButton_3_clicked() {
		vW->clear();
		for (int i = 0; i < P.length(); i++) {
			while (P[i].length() > 0) {
				P[i].removeLast();
			}
		}
		P.removeLast();
		P.resize(0);
		while (colorInfo.size() > 0) {
			colorInfo.removeLast();
		}
		while (p.size() > 0) {
			p.removeLast();
		}
		vW->setMove(false);
		vW->setNewImage(false);
		for (int i = 0; i < 500; i++) {
			for (int j = 0; j < vW->Z[i].size(); j++) {
				vW->Z[i][j] = -DBL_MAX;
			}
		}
		colorInfo.resize(0);
		ui->textEdit->setText("");
		while (text.size() > 0) {
			text.removeLast();
		}
	}
};
