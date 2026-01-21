#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStandardPaths>
#include <QFileDialog>
#include <QDialog>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QGuiApplication>


class _gl_widget;

class _window : public QMainWindow
{
    Q_OBJECT

public:
    _window();

private:
  _gl_widget *GL_widget;
};

#endif
