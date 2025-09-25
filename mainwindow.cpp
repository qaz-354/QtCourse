#include "mainwindow.h"
#include "ui_mainwindow.h"

void MainWindow::initUI()
{
    fLabCurFile = new QLabel;
    fLabCurFile->setMidLineWidth(150);
    fLabCurFile->setText("当前文件：");
    ui->statusbar->addWidget(fLabCurFile);

    progressBar = new QProgressBar;
    progressBar->setMinimum(5);
    progressBar->setMaximum(50);
    progressBar->setValue(ui->textEdit->font().pointSize());
    ui->statusbar->addWidget(progressBar);

    spinFontSize = new QSpinBox;
    spinFontSize->setMaximum(5);
    spinFontSize->setMaximum(50);
    ui->toolBar->addWidget(new QLabel("字体大小"));
    ui->toolBar->addWidget(spinFontSize);

    comboFont = new QFontComboBox;
    ui->toolBar->addWidget(new QLabel("字体"));
    ui->toolBar->addWidget(comboFont);
}

void MainWindow::initSingalSlots()
{
    connect(spinFontSize,SIGNAL(valueChanged(int)),
            this,SLOT(on_spinBoxFontSize_valueChanged(int)));
    connect(comboFont,SIGNAL(currentIndexChanged(const QString&)),
            this,SLOT(on_comboFont_currentIndexChanged(const QString&)));
    connect(ui->actAbout, &QAction::triggered, this, &MainWindow::onAboutButtonClicked);
}

void MainWindow::createAboutDialog()
{
    aboutDialog = new QDialog(this);
    aboutDialog->setWindowTitle("samp2_4");
    aboutDialog->setFixedSize(150, 100);

    QLabel *infoLabel = new QLabel("开发人员信息：温静怡\n学号：2023414290327", aboutDialog);
    infoLabel->setAlignment(Qt::AlignCenter);

    QPushButton *okButton = new QPushButton("OK", aboutDialog);
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(okButton);

    QVBoxLayout *layout = new QVBoxLayout(aboutDialog);
    layout->addWidget(infoLabel);
    layout->addLayout(btnLayout);

    connect(okButton, &QPushButton::clicked, aboutDialog, &QDialog::close);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    initUI();
    initSingalSlots();
    createAboutDialog();
    setCentralWidget(ui->textEdit);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actFontBold_toggled(bool arg1)
{
    QTextCharFormat fmt;
    if(arg1)
        fmt.setFontWeight(QFont::Bold);
    else
        fmt.setFontWeight(QFont::Normal);
    ui->textEdit->mergeCurrentCharFormat(fmt);
}


void MainWindow::on_actFontItalic_toggled(bool arg1)
{
    QTextCharFormat fmt;
    fmt.setFontItalic(arg1);
    ui->textEdit->mergeCurrentCharFormat(fmt);
}

void MainWindow::on_textEdit_copyAvailable(bool b)
{
    ui->actCut->setEnabled(b);
    ui->actCopy->setEnabled(b);
    ui->actPaste->setEnabled(ui->textEdit->canPaste());
}


void MainWindow::on_textEdit_selectionChanged()
{
    QTextCharFormat fmt;
    fmt=ui->textEdit->currentCharFormat();
    ui->actFontItalic->setChecked(fmt.fontItalic());
    ui->actFontBold->setChecked(fmt.font().bold());
    ui->actFontUnder->setChecked(fmt.fontUnderline());
}


void MainWindow::on_actFontUnder_toggled(bool arg1)
{
    QTextCharFormat fmt;
    fmt.setFontUnderline(arg1);
    ui->textEdit->mergeCurrentCharFormat(fmt);
}

void MainWindow::on_spinBoxFontSize_valueChanged(int aFontSize)
{
    QTextCharFormat fmt;
    fmt.setFontPointSize(aFontSize);
    ui->textEdit->mergeCurrentCharFormat(fmt);
    progressBar->setValue(aFontSize);
}

void MainWindow::on_comboFont_currentIndexChanged(const QString &arg1)
{
    QTextCharFormat fmt;
    fmt.setFontFamily(arg1);
    ui->textEdit->mergeCurrentCharFormat(fmt);
}

void MainWindow::onAboutButtonClicked()
{
   aboutDialog->exec();
}


