#ifndef FINDDIALOG_HPP
#define FINDDIALOG_HPP

#include<QDialog>
#include<QCheckBox>
#include<QLabel>
#include<QLineEdit>
#include<QPushButton>
#include<QHBoxLayout>
#include<QVBoxLayout>


class FindDialog:public QDialog
{
    Q_OBJECT
public:
    FindDialog(QWidget* parent=0);//the parent parameter specifies the parent widget .parent=0 means FindDialog has no parent

signals:
    void findNext(const QString& str , Qt::CaseSensitivity cs);
    void findPrevious(const QString& str,Qt::CaseSensitivity cs);

public slots:
    void enableFindButton(const QString&);
    void findClicked();

private:
    QCheckBox* caseCheckBox;
    QCheckBox* backwardCheckBox;
    QLabel* label;
    QLineEdit* lineEdit;
    QPushButton* findButton;
    QPushButton* closeButton;
};




#endif // FINDDIALOG_HPP
