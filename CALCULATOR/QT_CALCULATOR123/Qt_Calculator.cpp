#include <QApplication>
#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QStyle>
#include <QDebug>

class Calculator : public QWidget {
    Q_OBJECT
public:
    Calculator(QWidget* parent = nullptr) : QWidget(parent) {
        setWindowTitle("Qt Calculator");
        setFixedSize(320, 420);

        display = new QLineEdit("0");
        display->setReadOnly(true);
        display->setAlignment(Qt::AlignRight);
        display->setMinimumHeight(60);
        display->setStyleSheet("font-size:24px; padding:8px;");

        // Layouts
        QVBoxLayout* mainLayout = new QVBoxLayout(this);
        mainLayout->addWidget(display);

        QGridLayout* grid = new QGridLayout;
        grid->setSpacing(6);

        // Button labels in grid order
        const QStringList keys = {
            "C", "⌫", "+/-", "/",
            "7", "8", "9", "*",
            "4", "5", "6", "-",
            "1", "2", "3", "+",
            "0", ".", "=",
        };

        // Create buttons
        int row = 0, col = 0;
        int idx = 0;
        for (const QString &k : keys) {
            QPushButton* btn = new QPushButton(k);
            btn->setMinimumSize(64, 48);
            btn->setFocusPolicy(Qt::NoFocus);
            btn->setProperty("key", k);
            connect(btn, &QPushButton::clicked, this, [this, k](){ onButtonClicked(k); });

            // Place 0 spanning two columns
            if (k == "0") {
                grid->addWidget(btn, 4, 0, 1, 2);
                col = 2; // next column
            } else if (k == "=") {
                grid->addWidget(btn, 4, 2, 1, 2);
            } else {
                grid->addWidget(btn, row, col);
            }

            col++;
            if (col >= 4) { col = 0; row++; }
            idx++;
        }

        mainLayout->addLayout(grid);

        // State
        waitingForOperand = true;
        storedValue = 0.0;
        pendingOperator = QString();

        // Keyboard shortcuts: enable keyPressEvent by setting focus
        setFocusPolicy(Qt::StrongFocus);
    }

protected:
    void keyPressEvent(QKeyEvent* event) override {
        const int k = event->key();
        if (k >= Qt::Key_0 && k <= Qt::Key_9) {
            onDigitClicked(QString::number(k - Qt::Key_0));
            return;
        }
        if (k == Qt::Key_Period || k == Qt::Key_Comma) {
            onDotClicked();
            return;
        }
        if (k == Qt::Key_Plus) { onOperatorClicked("+"); return; }
        if (k == Qt::Key_Minus) { onOperatorClicked("-"); return; }
        if (k == Qt::Key_Asterisk) { onOperatorClicked("*"); return; }
        if (k == Qt::Key_Slash || k == Qt::Key_division) { onOperatorClicked("/"); return; }
        if (k == Qt::Key_Enter || k == Qt::Key_Return || k == Qt::Key_Equal) { onEqualsClicked(); return; }
        if (k == Qt::Key_Backspace) { onBackspace(); return; }
        if (k == Qt::Key_Escape) { onClearAll(); return; }

        QWidget::keyPressEvent(event);
    }

private slots:
    void onButtonClicked(const QString &text) {
        if (text == "C") { onClearAll(); }
        else if (text == "⌫") { onBackspace(); }
        else if (text == "+/-") { onToggleSign(); }
        else if (text == ".") { onDotClicked(); }
        else if (text == "+" || text == "-" || text == "*" || text == "/") { onOperatorClicked(text); }
        else if (text == "=") { onEqualsClicked(); }
        else { // digits
            onDigitClicked(text);
        }
    }

private:
    QLineEdit* display;
    bool waitingForOperand; // true if starting a new operand
    double storedValue;
    QString pendingOperator; // "+", "-", "*", "/"

    double displayValue() const {
        return display->text().toDouble();
    }

    void setDisplayValue(double value) {
        // Remove trailing zeros for integer values
        QString s = QString::number(value, 'g', 15);
        display->setText(s);
    }

    void onDigitClicked(const QString &digit) {
        if (waitingForOperand) {
            if (digit == "0") {
                display->setText("0");
            } else {
                display->setText(digit);
            }
            waitingForOperand = false;
        } else {
            if (display->text() == "0")
                display->setText(digit);
            else
                display->setText(display->text() + digit);
        }
    }

    void onDotClicked() {
        if (waitingForOperand) {
            display->setText("0.");
            waitingForOperand = false;
            return;
        }
        if (!display->text().contains('.'))
            display->setText(display->text() + '.');
    }

    void onToggleSign() {
        if (display->text().startsWith('-'))
            display->setText(display->text().mid(1));
        else if (display->text() != "0")
            display->setText("-" + display->text());
    }

    void onClearAll() {
        display->setText("0");
        waitingForOperand = true;
        storedValue = 0.0;
        pendingOperator.clear();
    }

    void onBackspace() {
        if (waitingForOperand) return;
        QString t = display->text();
        if (t.length() > 1) {
            t.chop(1);
            if (t == "-" || t == "" ) { t = "0"; waitingForOperand = true; }
            display->setText(t);
        } else {
            display->setText("0");
            waitingForOperand = true;
        }
    }

    void onOperatorClicked(const QString &op) {
        double operand = displayValue();
        if (!pendingOperator.isEmpty()) {
            // compute storedValue (pendingOperator) operand
            bool ok = compute(operand);
            if (!ok) { // error (e.g., divide by zero)
                display->setText("Error");
                pendingOperator.clear();
                waitingForOperand = true;
                return;
            }
            setDisplayValue(storedValue);
        } else {
            storedValue = operand;
        }
        pendingOperator = op;
        waitingForOperand = true;
    }

    void onEqualsClicked() {
        double operand = displayValue();
        if (pendingOperator.isEmpty()) {
            // nothing to do
            return;
        }
        bool ok = compute(operand);
        if (!ok) {
            display->setText("Error");
            pendingOperator.clear();
            waitingForOperand = true;
            return;
        }
        setDisplayValue(storedValue);
        pendingOperator.clear();
        waitingForOperand = true;
    }

    bool compute(double operand) {
        if (pendingOperator == "+") {
            storedValue += operand;
        } else if (pendingOperator == "-") {
            storedValue -= operand;
        } else if (pendingOperator == "*") {
            storedValue *= operand;
        } else if (pendingOperator == "/") {
            if (qFuzzyIsNull(operand)) return false; // divide by zero
            storedValue /= operand;
        } else {
            return false; // unknown operator
        }
        return true;
    }
};

//#include "moc_Qt_Calculator.cpp" // for some build systems; ignored if moc isn't run separately

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Calculator w;
    w.show();
    return a.exec();
}

//#include "Qt_Calculator.moc"
