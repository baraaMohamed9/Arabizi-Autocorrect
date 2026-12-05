#include "mainwindow.h"
#include "SpellChecker.h"
#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <qcoreapplication.h>
#include <QMessageBox>

int main(int argc, char *argv[]) {

  QApplication a(argc, argv);


  // Load dictionary 
  SpellChecker *SP = new SpellChecker;

  QDir appDir(QCoreApplication::applicationDirPath());
  QString dictionaryPath = appDir.filePath("data/dictionary.txt");

  auto result = SP->loadDictionary(dictionaryPath.toStdString());

  if(!result.ok){
    QMessageBox::critical(nullptr, "Error", "Could not load the dictionary.");
    return 1;
  }

  MainWindow w(SP);
  w.show();
  return QApplication::exec();
}