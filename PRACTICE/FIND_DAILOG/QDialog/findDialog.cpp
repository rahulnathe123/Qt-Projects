#include<QtGui>
#include "findDialog.hpp"
#include<QHBoxLayout>
#include<QVBoxLayout>

FindDialog::FindDialog(QWidget* parent):QDialog(parent)
{
    label = new QLabel(tr("Find &what"));
    lineEdit = new QLineEdit;
    label->setBuddy(lineEdit);

    caseCheckBox = new QCheckBox(tr("Match &Case"));
    backwardCheckBox = new QCheckBox(tr("Search &backward"));

    findButton = new QPushButton(tr("find"));
    findButton->setDefault(true);
    findButton->setEnabled(false);

    closeButton = new QPushButton(tr("close"));

    this->connect(lineEdit,SIGNAL(textChanged(const QString)),this,SLOT(enableFindButton(const QString)));
    this->connect(findButton,SIGNAL(clicked()),this,SLOT(findClicked()));
    this->connect(closeButton,SIGNAL(clicked()),this,SLOT(close()));

    QHBoxLayout* topLeftLayout = new QHBoxLayout;
    topLeftLayout->addWidget(label);
    topLeftLayout->addWidget(lineEdit);

    QVBoxLayout* leftSide = new QVBoxLayout;
    leftSide->addLayout(topLeftLayout);
    leftSide->addWidget(caseCheckBox);
    leftSide->addWidget(backwardCheckBox);

    QVBoxLayout* rightSide = new QVBoxLayout;
    rightSide->addWidget(findButton);
    rightSide->addWidget(closeButton);

    QHBoxLayout* mainLayout = new QHBoxLayout;
    mainLayout->addLayout(leftSide);
    mainLayout->addLayout(rightSide);

    this->setLayout(mainLayout);
    this->setWindowTitle(tr("FIND"));
    this->setFixedHeight(sizeHint().height());
}

void FindDialog::findClicked()
{
    QString text = lineEdit->text();
    Qt::CaseSensitivity cs = caseCheckBox->isChecked()?Qt::CaseSensitive:Qt::CaseInsensitive;
    if(backwardCheckBox->isChecked())
    {
        emit findPrevious(text , cs);
    }
    else
    {
        emit findNext(text , cs);
    }
}

void FindDialog::enableFindButton(const QString& text)
{
    findButton->setEnabled(!text.isEmpty());
}

