#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QPushButton>
#include <QTextEdit>
#include <QTextCursor>
#include <QFont>
#include <QString>
#include <QIcon>
#include <QComboBox>
#include <QGroupBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QCheckBox>
#include <QMessageBox>
#include <QShortcut>
#include <QKeySequence>
#include <QStatusBar>
#include <QSlider>
#include <QColorDialog>
#include <QKeyEvent>
#include <QStyle>
#include <QTimer>
#include <QPoint>
#include <QPainter>
#include <QPixmap>
#include <QPen>
#include <vector>
#include <queue>
#include <ctime>
#include <cstdlib>
#include <cmath>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QTableWidget>
#include <QHeaderView>
#include <QDialogButtonBox>
#include <QInputDialog>
#include <QSoundEffect>
#include <QUrl>

// A simple GUI Window for the Maze
class MazeWindow : public QWidget {
public:
    MazeWindow() {
        setWindowTitle("Labyrinten Qt");

        // Initialize SQLite Database
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("maze_game.db");
        if (db.open()) {
            QSqlQuery query;
            query.exec("CREATE TABLE IF NOT EXISTS mazes ("
                       "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                       "width INTEGER, height INTEGER, theme TEXT, "
                       "layout TEXT, created_at DATETIME DEFAULT CURRENT_TIMESTAMP)");
            query.exec("CREATE TABLE IF NOT EXISTS leaderboard ("
                       "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                       "name TEXT, time INTEGER, created_at DATETIME DEFAULT CURRENT_TIMESTAMP)");
        }

        // Generate a procedural icon (Maze style)
        QPixmap appIcon(64, 64);
        appIcon.fill(QColor(30, 30, 30));
        QPainter p(&appIcon);
        p.setPen(QPen(QColor(0, 255, 255), 4)); // Cyan color
        p.drawRect(4, 4, 56, 56);               // Border
        p.drawLine(32, 4, 32, 32);              // Path
        p.drawLine(32, 32, 60, 32);
        p.end();
        setWindowIcon(QIcon(appIcon));

        // Initialize Sound Effects
        coinSound = new QSoundEffect(this);
        coinSound->setSource(QUrl::fromLocalFile("coin.wav"));
        coinSound->setVolume(0.5f);

        wallSound = new QSoundEffect(this);
        wallSound->setSource(QUrl::fromLocalFile("wall.wav"));
        wallSound->setVolume(0.5f);

        customBgColor = Qt::white;
        customTextColor = Qt::black;
        playerSymbol = "@";
        playerColor = "#FF00FF";
        resize(800, 600);

        // Layouts
        auto *mainLayout = new QVBoxLayout(this);
        auto *settingsGroup = new QGroupBox("Game Settings", this);
        auto *groupLayout = new QVBoxLayout(settingsGroup);
        auto *controlsLayout = new QHBoxLayout();

        // Controls
        auto *lblWidth = new QLabel("Width:", this);
        widthSpin = new QSpinBox(this);
        widthSpin->setRange(5, 150);
        widthSpin->setValue(50);

        auto *lblHeight = new QLabel("Height:", this);
        heightSpin = new QSpinBox(this);
        heightSpin->setRange(5, 100);
        heightSpin->setValue(20);

        auto *lblTheme = new QLabel("Theme:", this);
        themeCombo = new QComboBox(this);
        themeCombo->addItem("Classic");
        themeCombo->addItem("Matrix");
        themeCombo->addItem("Fire");
        themeCombo->addItem("Ocean");
        themeCombo->addItem("Neon");
        themeCombo->addItem("Gold");
        themeCombo->addItem("Cyberpunk");
        themeCombo->addItem("Custom");
        themeCombo->addItem("Rainbow");

        auto *lblDensity = new QLabel("Density:", this);
        densitySlider = new QSlider(Qt::Horizontal, this);
        densitySlider->setRange(0, 100);
        densitySlider->setValue(90);

        auto *lblZoom = new QLabel("Zoom:", this);
        zoomSlider = new QSlider(Qt::Horizontal, this);
        zoomSlider->setRange(5, 40);
        zoomSlider->setValue(12);

        auto *btnTri = new QPushButton("Triangle", this);
        auto *btnSqr = new QPushButton("Square", this);
        auto *btnCir = new QPushButton("Circle", this);

        auto *btnPickBg = new QPushButton("Bg Color", this);
        auto *btnPickText = new QPushButton("Text Color", this);

        auto *btnGenerate = new QPushButton(style()->standardIcon(QStyle::SP_MediaPlay), "Start Game", this);
        auto *btnRandom = new QPushButton(style()->standardIcon(QStyle::SP_BrowserReload), "Randomize", this);
        auto *btnSave = new QPushButton(style()->standardIcon(QStyle::SP_DialogSaveButton), "Save Maze", this);
        auto *btnExportDB = new QPushButton(style()->standardIcon(QStyle::SP_ComputerIcon), "Export to DB", this);
        auto *btnLoadDB = new QPushButton(style()->standardIcon(QStyle::SP_DialogOpenButton), "Load from DB", this);
        auto *btnLeaderboard = new QPushButton(style()->standardIcon(QStyle::SP_FileDialogListView), "Leaderboard", this);
        auto *btnHelp = new QPushButton(style()->standardIcon(QStyle::SP_DialogHelpButton), "Help", this);
        auto *btnSolve = new QPushButton(style()->standardIcon(QStyle::SP_MediaSeekForward), "Solve", this);
        auto *btnReset = new QPushButton(style()->standardIcon(QStyle::SP_DialogResetButton), "Reset", this);
        auto *btnPause = new QPushButton(style()->standardIcon(QStyle::SP_MediaPause), "Pause", this);
        auto *btnTeleport = new QPushButton(style()->standardIcon(QStyle::SP_ArrowUp), "Teleport", this);
        auto *btnBomb = new QPushButton(style()->standardIcon(QStyle::SP_MessageBoxWarning), "Bomb", this);
        auto *btnAutoSearch = new QPushButton(style()->standardIcon(QStyle::SP_CommandLink), "Auto Search", this);
        auto *chkStatusBar = new QCheckBox("Show Status Bar", this);
        chkStatusBar->setChecked(true);
        auto *chkDarkMode = new QCheckBox("Dark Mode", this);
        chkFogOfWar = new QCheckBox("Fog of War", this);
        chkTwoPlayer = new QCheckBox("2 Player Mode", this);
        chkTrail = new QCheckBox("Show Trail", this);

        controlsLayout->addWidget(lblWidth);
        controlsLayout->addWidget(widthSpin);
        controlsLayout->addWidget(lblHeight);
        controlsLayout->addWidget(heightSpin);
        controlsLayout->addWidget(lblTheme);
        controlsLayout->addWidget(themeCombo);
        controlsLayout->addWidget(lblDensity);
        controlsLayout->addWidget(densitySlider);
        controlsLayout->addWidget(lblZoom);
        controlsLayout->addWidget(zoomSlider);
        controlsLayout->addWidget(btnPickBg);
        controlsLayout->addWidget(btnPickText);

        auto *avatarLayout = new QHBoxLayout();
        avatarLayout->addWidget(new QLabel("Avatar:", this));
        avatarLayout->addWidget(btnTri);
        avatarLayout->addWidget(btnSqr);
        avatarLayout->addWidget(btnCir);
        
        groupLayout->addLayout(controlsLayout);
        groupLayout->addLayout(avatarLayout);
        groupLayout->addWidget(chkStatusBar);
        groupLayout->addWidget(chkDarkMode);
        groupLayout->addWidget(chkFogOfWar);
        groupLayout->addWidget(chkTwoPlayer);
        groupLayout->addWidget(chkTrail);
        groupLayout->addWidget(btnRandom);
        groupLayout->addWidget(btnGenerate);
        groupLayout->addWidget(btnSave);
        groupLayout->addWidget(btnExportDB);
        groupLayout->addWidget(btnLoadDB);
        groupLayout->addWidget(btnLeaderboard);
        groupLayout->addWidget(btnSolve);
        groupLayout->addWidget(btnReset);
        groupLayout->addWidget(btnPause);
        groupLayout->addWidget(btnTeleport);
        groupLayout->addWidget(btnBomb);
        groupLayout->addWidget(btnAutoSearch);
        groupLayout->addWidget(btnHelp);
        
        mainLayout->addWidget(settingsGroup);

        // Display Area (using Monospace font to align characters)
        displayArea = new QTextEdit(this);
        displayArea->setReadOnly(true);
        displayArea->setLineWrapMode(QTextEdit::NoWrap);
        displayArea->setFocusPolicy(Qt::NoFocus);
        
        QFont font("Monospace");
        font.setStyleHint(QFont::Monospace);
        font.setPointSize(12);
        displayArea->setFont(font);
        
        mainLayout->addWidget(displayArea);

        // Status Bar
        statusBar = new QStatusBar(this);
        mainLayout->addWidget(statusBar);

        // Timer for viewing duration
        timeLabel = new QLabel("Time: 0s", this);
        statusBar->addPermanentWidget(timeLabel);
        elapsedSeconds = 0;
        
        scoreLabel = new QLabel("Score: 0", this);
        statusBar->addPermanentWidget(scoreLabel);

        timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, [this]() {
            elapsedSeconds++;
            timeLabel->setText(QString("Time: %1s").arg(elapsedSeconds));
        });
        timer->start(1000);
        
        solveTimer = new QTimer(this);
        connect(solveTimer, &QTimer::timeout, this, [this]() {
            bfsStep();
        });

        npcTimer = new QTimer(this);
        connect(npcTimer, &QTimer::timeout, this, [this]() {
            moveNPC();
        });

        autoSearchTimer = new QTimer(this);
        connect(autoSearchTimer, &QTimer::timeout, this, [this]() {
            autoMovePlayer();
        });

        boostDurationTimer = new QTimer(this);
        boostDurationTimer->setSingleShot(true);
        connect(boostDurationTimer, &QTimer::timeout, this, [this]() {
            speedBoostActive = false;
            statusBar->showMessage("Speed Boost expired.", 2000);
        });

        ghostDurationTimer = new QTimer(this);
        ghostDurationTimer->setSingleShot(true);
        connect(ghostDurationTimer, &QTimer::timeout, this, [this]() {
            ghostModeActive = false;
            statusBar->showMessage("Ghost Mode expired.", 2000);
        });

        connect(chkStatusBar, &QCheckBox::toggled, statusBar, &QStatusBar::setVisible);

        connect(chkDarkMode, &QCheckBox::toggled, this, [](bool checked) {
            if (checked) {
                QPalette darkPalette;
                darkPalette.setColor(QPalette::Window, QColor(53, 53, 53));
                darkPalette.setColor(QPalette::WindowText, Qt::white);
                darkPalette.setColor(QPalette::Base, QColor(25, 25, 25));
                darkPalette.setColor(QPalette::AlternateBase, QColor(53, 53, 53));
                darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
                darkPalette.setColor(QPalette::ToolTipText, Qt::white);
                darkPalette.setColor(QPalette::Text, Qt::white);
                darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
                darkPalette.setColor(QPalette::ButtonText, Qt::white);
                darkPalette.setColor(QPalette::BrightText, Qt::red);
                darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
                darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
                darkPalette.setColor(QPalette::HighlightedText, Qt::black);
                qApp->setPalette(darkPalette);
            } else {
                qApp->setPalette(QPalette());
            }
        });

        connect(chkFogOfWar, &QCheckBox::toggled, this, [this](bool) {
            renderMaze();
        });

        connect(chkTwoPlayer, &QCheckBox::toggled, this, [this](bool) {
            player2Pos = QPoint(0, 0);
            renderMaze();
            updateScoreLabel();
            this->setFocus();
        });

        connect(chkTrail, &QCheckBox::toggled, this, [this](bool) {
            renderMaze();
        });

        connect(zoomSlider, &QSlider::valueChanged, this, [this](int value) {
            QFont font = displayArea->font();
            font.setPointSize(value);
            displayArea->setFont(font);
        });

        connect(btnTri, &QPushButton::clicked, this, [this]() {
            playerSymbol = "\u25B2"; // Triangle
            playerColor = "#FF0000"; // Red
            renderMaze();
            this->setFocus();
        });

        connect(btnSqr, &QPushButton::clicked, this, [this]() {
            playerSymbol = "\u25A0"; // Square
            playerColor = "#0000FF"; // Blue
            renderMaze();
            this->setFocus();
        });

        connect(btnCir, &QPushButton::clicked, this, [this]() {
            playerSymbol = "\u25CF"; // Circle
            playerColor = "#00FF00"; // Green
            renderMaze();
            this->setFocus();
        });

        // Connect Button Signal to Slot (using lambda to avoid MOC requirement)
        connect(btnGenerate, &QPushButton::clicked, this, [this]() {
            QMessageBox msgBox;
            msgBox.setWindowTitle("Start Game");
            msgBox.setText("Choose generation mode:");
            QPushButton *btnSettings = msgBox.addButton("Use Settings", QMessageBox::AcceptRole);
            QPushButton *btnSurprise = msgBox.addButton("Surprise Me", QMessageBox::ActionRole);
            msgBox.addButton(QMessageBox::Cancel);

            msgBox.exec();

            if (msgBox.clickedButton() == btnSettings) {
                generateMaze();
                QMessageBox::information(this, "Game Started", "Maze generated.\nCan you solve it?");
            } else if (msgBox.clickedButton() == btnSurprise) {
                widthSpin->setValue(std::rand() % 100 + 10);
                heightSpin->setValue(std::rand() % 50 + 10);
                densitySlider->setValue(std::rand() % 101);
                generateMaze();
                QMessageBox::information(this, "Game Started", "Random maze generated.\nGood luck!");
            }
        });

        connect(btnAutoSearch, &QPushButton::clicked, this, [this]() {
            if (autoSearchTimer->isActive()) {
                autoSearchTimer->stop();
            } else {
                autoSearchTimer->start(150);
            }
        });

        connect(btnRandom, &QPushButton::clicked, this, [this]() {
            widthSpin->setValue(std::rand() % 100 + 10);
            heightSpin->setValue(std::rand() % 50 + 10);
            densitySlider->setValue(std::rand() % 101);
            generateMaze();
        });

        connect(btnSave, &QPushButton::clicked, this, [this]() {
            QString fileName = QFileDialog::getSaveFileName(this, "Save Maze", "", "Text Files (*.txt);;All Files (*)");
            if (fileName.isEmpty())
                return;

            QFile file(fileName);
            if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QMessageBox::warning(this, "Error", "Could not save file");
                return;
            }

            QTextStream out(&file);
            out << displayArea->toPlainText();
            file.close();
            QMessageBox::information(this, "Success", "Maze saved successfully!");
            statusBar->showMessage("Maze saved successfully!", 5000);
        });

        connect(btnExportDB, &QPushButton::clicked, this, [this]() {
            QSqlDatabase db = QSqlDatabase::database();
            if (!db.isOpen()) {
                QMessageBox::critical(this, "Database Error", "Could not open database.");
                return;
            }
            
            // Serialize grid to string of numbers for playable reloading
            QString gridData;
            for (const auto& row : grid) {
                for (int cell : row) {
                    gridData += QString::number(cell) + " ";
                }
            }

            QSqlQuery query;
            query.prepare("INSERT INTO mazes (width, height, theme, layout) VALUES (:w, :h, :t, :l)");
            query.bindValue(":w", widthSpin->value());
            query.bindValue(":h", heightSpin->value());
            query.bindValue(":t", themeCombo->currentText());
            query.bindValue(":l", gridData);
            if (query.exec()) QMessageBox::information(this, "Success", "Maze exported to SQLite database!");
            else QMessageBox::critical(this, "Export Error", query.lastError().text());
        });

        connect(btnLoadDB, &QPushButton::clicked, this, [this]() {
            QSqlDatabase db = QSqlDatabase::database();
            if (!db.isOpen()) return;

            QDialog dlg(this);
            dlg.setWindowTitle("Load Maze from DB");
            dlg.resize(600, 400);
            auto *layout = new QVBoxLayout(&dlg);

            auto *table = new QTableWidget(&dlg);
            table->setColumnCount(4);
            table->setHorizontalHeaderLabels({"ID", "Size", "Theme", "Date"});
            table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
            table->setSelectionBehavior(QAbstractItemView::SelectRows);
            table->setSelectionMode(QAbstractItemView::SingleSelection);
            table->setEditTriggers(QAbstractItemView::NoEditTriggers);

            QSqlQuery query("SELECT id, width, height, theme, created_at FROM mazes ORDER BY created_at DESC");
            int row = 0;
            while (query.next()) {
                table->insertRow(row);
                table->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
                QString size = query.value(1).toString() + "x" + query.value(2).toString();
                table->setItem(row, 1, new QTableWidgetItem(size));
                table->setItem(row, 2, new QTableWidgetItem(query.value(3).toString()));
                table->setItem(row, 3, new QTableWidgetItem(query.value(4).toString()));
                row++;
            }

            layout->addWidget(table);
            auto *btns = new QDialogButtonBox(QDialogButtonBox::Open | QDialogButtonBox::Cancel, &dlg);
            layout->addWidget(btns);

            connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
            connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

            if (dlg.exec() == QDialog::Accepted) {
                int currentRow = table->currentRow();
                if (currentRow != -1) {
                    QString id = table->item(currentRow, 0)->text();
                    
                    QSqlQuery q;
                    q.prepare("SELECT width, height, theme, layout FROM mazes WHERE id = :id");
                    q.bindValue(":id", id);
                    if (q.exec() && q.next()) {
                        int w = q.value(0).toInt();
                        int h = q.value(1).toInt();
                        QString theme = q.value(2).toString();
                        QString layout = q.value(3).toString();

                        widthSpin->setValue(w);
                        heightSpin->setValue(h);
                        themeCombo->setCurrentText(theme);
                        
                        // Parse layout back into grid
                        grid.assign(h, std::vector<int>(w));
                        QStringList tokens = layout.split(" ", Qt::SkipEmptyParts);
                        int idx = 0;
                        for(int i=0; i<h; ++i) {
                            for(int j=0; j<w; ++j) {
                                if(idx < tokens.size()) grid[i][j] = tokens[idx++].toInt();
                                else grid[i][j] = 0;
                            }
                        }
                        
                        // Reset game state
                        playerPos = QPoint(0,0);
                        player2Pos = QPoint(0,0);
                        score1 = 0; score2 = 0;
                        updateScoreLabel();
                        trailGrid.assign(h, std::vector<int>(w, 0));
                        solutionPath.assign(h, std::vector<bool>(w, false));
                        bfsVisited.clear();
                        
                        // Find a spot for NPC
                        do {
                            npcPos = QPoint(std::rand() % w, std::rand() % h);
                        } while (grid[npcPos.y()][npcPos.x()] != 0 || npcPos == playerPos);
                        
                        renderMaze();
                        npcTimer->start(std::rand() % 600 + 200);
                        statusBar->showMessage("Maze loaded from DB", 3000);
                        this->setFocus();
                    }
                }
            }
        });

        connect(btnLeaderboard, &QPushButton::clicked, this, [this]() {
            QSqlDatabase db = QSqlDatabase::database();
            if (!db.isOpen()) return;

            QDialog dlg(this);
            dlg.setWindowTitle("Leaderboard - Top 10 Fastest Times");
            dlg.resize(400, 300);
            auto *layout = new QVBoxLayout(&dlg);

            auto *table = new QTableWidget(&dlg);
            table->setColumnCount(3);
            table->setHorizontalHeaderLabels({"Rank", "Name", "Time (s)"});
            table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
            table->verticalHeader()->setVisible(false);
            table->setEditTriggers(QAbstractItemView::NoEditTriggers);

            QSqlQuery query("SELECT name, time FROM leaderboard ORDER BY time ASC LIMIT 10");
            int row = 0;
            while (query.next()) {
                table->insertRow(row);
                table->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
                table->setItem(row, 1, new QTableWidgetItem(query.value(0).toString()));
                table->setItem(row, 2, new QTableWidgetItem(query.value(1).toString()));
                row++;
            }

            layout->addWidget(table);
            auto *btnOk = new QPushButton("Close", &dlg);
            layout->addWidget(btnOk);
            connect(btnOk, &QPushButton::clicked, &dlg, &QDialog::accept);

            dlg.exec();
        });

        connect(btnSolve, &QPushButton::clicked, this, [this]() {
            solveMaze();
        });

        connect(btnHelp, &QPushButton::clicked, this, [this]() {
            QMessageBox::information(this, "Game Instructions",
                "Welcome to Labyrinten!\n\n"
                "1. Set the Width and Height of the maze.\n"
                "2. Choose a Theme (Classic, Matrix, Fire, Ocean).\n"
                "3. Click 'Start Game' to generate a new maze.\n"
                "4. Use 'Randomize' for random dimensions.\n"
                "5. Click 'Solve' to find a path.\n"
                "6. Click 'Save Maze' to export the result to a text file.\n\n"
                "Shortcuts:\nCtrl+S: Save\nCtrl+R: Randomize");
        });

        connect(btnReset, &QPushButton::clicked, this, [this]() {
            widthSpin->setValue(50);
            heightSpin->setValue(20);
            themeCombo->setCurrentIndex(0);
            densitySlider->setValue(90);
            zoomSlider->setValue(12);
            generateMaze();
            statusBar->showMessage("Settings reset to default", 3000);
        });

        connect(btnPause, &QPushButton::clicked, this, [this, btnPause]() {
            if (timer->isActive()) {
                timer->stop();
                npcTimer->stop();
                autoSearchTimer->stop();
                btnPause->setText("Resume");
                btnPause->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
            } else {
                timer->start(1000);
                npcTimer->start(std::rand() % 600 + 200);
                btnPause->setText("Pause");
                btnPause->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
            }
        });

        connect(btnTeleport, &QPushButton::clicked, this, [this]() {
            if (grid.empty()) return;
            int w = grid[0].size();
            int h = grid.size();
            QPoint newPos;
            int attempts = 0;
            // Find a valid spot (not wall, not NPC, not Player 2)
            do {
                newPos = QPoint(std::rand() % w, std::rand() % h);
                attempts++;
            } while ((grid[newPos.y()][newPos.x()] != 0 && grid[newPos.y()][newPos.x()] != 20) 
                     || newPos == npcPos 
                     || (chkTwoPlayer->isChecked() && newPos == player2Pos)
                     || attempts < 1000);
            
            if (grid[newPos.y()][newPos.x()] == 0 || grid[newPos.y()][newPos.x()] == 20) {
                playerPos = newPos;
                renderMaze();
                this->setFocus();
            }
        });

        connect(btnBomb, &QPushButton::clicked, this, [this]() {
            if (grid.empty()) return;
            int w = grid[0].size();
            int h = grid.size();
            int px = playerPos.x();
            int py = playerPos.y();
            bool boom = false;

            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    int nx = px + dx;
                    int ny = py + dy;
                    if (nx >= 0 && nx < w && ny >= 0 && ny < h) {
                        if (grid[ny][nx] != 0 && grid[ny][nx] != 20) { // Destroy walls, spare coins
                            grid[ny][nx] = 0;
                            boom = true;
                        }
                    }
                }
            }
            if (boom) {
                renderMaze();
                statusBar->showMessage("Boom! Walls destroyed.", 2000);
                this->setFocus();
            }
        });

        // Keyboard Shortcuts
        auto *shortcutSave = new QShortcut(QKeySequence("Ctrl+S"), this);
        connect(shortcutSave, &QShortcut::activated, btnSave, &QPushButton::click);

        auto *shortcutRandom = new QShortcut(QKeySequence("Ctrl+R"), this);
        connect(shortcutRandom, &QShortcut::activated, btnRandom, &QPushButton::click);

        connect(btnPickBg, &QPushButton::clicked, this, [this]() {
            QColor color = QColorDialog::getColor(customBgColor, this, "Select Background Color");
            if (color.isValid()) {
                customBgColor = color;
                themeCombo->setCurrentIndex(7); // Custom
                generateMaze();
            }
        });

        connect(btnPickText, &QPushButton::clicked, this, [this]() {
            QColor color = QColorDialog::getColor(customTextColor, this, "Select Text Color");
            if (color.isValid()) {
                customTextColor = color;
                themeCombo->setCurrentIndex(7); // Custom
                generateMaze();
            }
        });

        // Generate once on startup
        generateMaze();
    }

protected:
    void keyPressEvent(QKeyEvent *event) override {
        if (grid.empty()) return;
        
        int w = grid[0].size();
        int h = grid.size();
        int x = playerPos.x();
        int oldX = x;
        int y = playerPos.y();
        int oldY = y;
        int x2 = player2Pos.x();
        int y2 = player2Pos.y();
        bool twoPlayer = chkTwoPlayer->isChecked();
        bool moved = false;
        
        // Player 1 Controls (WASD) - or Arrows if 1-player mode
        if (event->key() == Qt::Key_W || (!twoPlayer && event->key() == Qt::Key_Up)) { y--; moved = true; }
        else if (event->key() == Qt::Key_S || (!twoPlayer && event->key() == Qt::Key_Down)) { y++; moved = true; }
        else if (event->key() == Qt::Key_A || (!twoPlayer && event->key() == Qt::Key_Left)) { x--; moved = true; }
        else if (event->key() == Qt::Key_D || (!twoPlayer && event->key() == Qt::Key_Right)) { x++; moved = true; }
        
        // Player 2 Controls (Arrows) - Only in 2-player mode
        bool p2Moved = false;
        if (twoPlayer) {
            if (event->key() == Qt::Key_Up) { y2--; p2Moved = true; }
            else if (event->key() == Qt::Key_Down) { y2++; p2Moved = true; }
            else if (event->key() == Qt::Key_Left) { x2--; p2Moved = true; }
            else if (event->key() == Qt::Key_Right) { x2++; p2Moved = true; }
        }
        
        if (!moved && !p2Moved) {
            QWidget::keyPressEvent(event);
            return;
        }

        // Update Player 1
        bool isWall = (grid[y][x] >= 1 && grid[y][x] <= 11);
        bool isWalkable = (grid[y][x] == 0 || grid[y][x] == 20 || grid[y][x] == 30 || grid[y][x] == 40);

        if (moved && x >= 0 && x < w && y >= 0 && y < h && (isWalkable || (ghostModeActive && isWall))) {
            trailGrid[playerPos.y()][playerPos.x()] = 1;
            if (grid[y][x] == 20) {
                coinSound->play();
                score1 += 10;
                grid[y][x] = 0;
                updateScoreLabel();
            } else if (grid[y][x] == 30) {
                activateSpeedBoost();
                grid[y][x] = 0;
            } else if (grid[y][x] == 40) {
                activateGhostMode();
                grid[y][x] = 0;
            }
            
            // Speed Boost Effect: Try to move one more step
            if (speedBoostActive) {
                int dx = x - oldX;
                int dy = y - oldY;
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 0 && nx < w && ny >= 0 && ny < h && (grid[ny][nx] == 0 || grid[ny][nx] == 20 || grid[ny][nx] == 30 || grid[ny][nx] == 40)) {
                    x = nx;
                    y = ny;
                    if (grid[y][x] == 20) { score1 += 10; grid[y][x] = 0; updateScoreLabel(); coinSound->play(); }
                    else if (grid[y][x] == 30) { activateSpeedBoost(); grid[y][x] = 0; }
                    else if (grid[y][x] == 40) { activateGhostMode(); grid[y][x] = 0; }
                    trailGrid[y-dy][x-dx] = 1; // Mark intermediate step
                }
            }

            playerPos = QPoint(x, y);
            if (playerPos == npcPos) {
                score1 += 100;
                updateScoreLabel();
                handleVictory("You caught the shape! You Win!");
                return;
            }
            if (x == w - 1 && y == h - 1) {
                handleVictory(twoPlayer ? "Player 1 Wins!" : "You reached the exit!");
                return;
            }
        } else if (moved) {
            wallSound->play();
        }

        // Update Player 2
        bool isWall2 = (grid[y2][x2] >= 1 && grid[y2][x2] <= 11);
        bool isWalkable2 = (grid[y2][x2] == 0 || grid[y2][x2] == 20 || grid[y2][x2] == 30 || grid[y2][x2] == 40);

        if (p2Moved && x2 >= 0 && x2 < w && y2 >= 0 && y2 < h && (isWalkable2 || (ghostModeActive && isWall2))) {
            trailGrid[player2Pos.y()][player2Pos.x()] = 2;
            if (grid[y2][x2] == 20) {
                coinSound->play();
                score2 += 10;
                grid[y2][x2] = 0;
                updateScoreLabel();
            } else if (grid[y2][x2] == 30) {
                activateSpeedBoost();
                grid[y2][x2] = 0;
            } else if (grid[y2][x2] == 40) {
                activateGhostMode();
                grid[y2][x2] = 0;
            }
            player2Pos = QPoint(x2, y2);
            if (player2Pos == npcPos) {
                score2 += 100;
                updateScoreLabel();
                handleVictory("Player 2 caught the shape! You Win!");
                return;
            }
            if (x2 == w - 1 && y2 == h - 1) {
                handleVictory("Player 2 Wins!");
                return;
            }
        } else if (p2Moved) {
            wallSound->play();
        }
        
        renderMaze();
    }

private:
    QSpinBox *widthSpin;
    QSpinBox *heightSpin;
    QComboBox *themeCombo;
    QSlider *densitySlider;
    QSlider *zoomSlider;
    QCheckBox *chkFogOfWar;
    QCheckBox *chkTwoPlayer;
    QCheckBox *chkTrail;
    QTextEdit *displayArea;
    QStatusBar *statusBar;
    QColor customBgColor;
    QColor customTextColor;
    QTimer *timer;
    QLabel *timeLabel;
    QLabel *scoreLabel;
    int score1 = 0;
    int score2 = 0;
    int elapsedSeconds;
    std::vector<std::vector<int>> grid;
    std::vector<std::vector<int>> trailGrid;
    std::vector<std::vector<bool>> solutionPath;
    std::vector<std::vector<QPoint>> bfsParent;
    std::vector<std::vector<bool>> bfsVisited;
    std::queue<QPoint> bfsQueue;
    QPoint bfsEnd;
    QPoint playerPos;
    QPoint npcPos;
    QPoint player2Pos;
    QString playerSymbol;
    QString playerColor;
    QTimer *solveTimer;
    QTimer *npcTimer;
    QTimer *autoSearchTimer;
    QTimer *boostDurationTimer;
    QTimer *ghostDurationTimer;
    bool speedBoostActive;
    bool ghostModeActive;
    QSoundEffect *coinSound;
    QSoundEffect *wallSound;
 // Maze characters mapping
    const QString mazeChars[12] = {
        " ", "\u2563", "\u2551", "\u2557", "\u255D", "\u256C",
        "\u2550", "\u2560", "\u2566", "\u2569", "\u2554", "\u256C"
    };

    void generateMaze() {
        int w = widthSpin->value();
        int h = heightSpin->value();
        int density = densitySlider->value();
        
        solveTimer->stop();
        bfsVisited.clear();
        npcTimer->stop();
        autoSearchTimer->stop();
        score1 = 0;
        score2 = 0;
        elapsedSeconds = 0;
        speedBoostActive = false;
        boostDurationTimer->stop();
        ghostModeActive = false;
        ghostDurationTimer->stop();
        updateScoreLabel();
        this->setFocus();
        
        // Initialize grid and solution path
        grid.assign(h, std::vector<int>(w));
        trailGrid.assign(h, std::vector<int>(w, 0));
        solutionPath.assign(h, std::vector<bool>(w, false));

        for (int i = 0; i < h; ++i) {
            for (int j = 0; j < w; ++j) {
                if ((std::rand() % 100) < density) {
                    grid[i][j] = (std::rand() % 11) + 1; // 1-11 (Walls)
                } else {
                    grid[i][j] = 0; // 0 (Space)
                }
            }
        }
        
        // Place coins (value 20)
        for (int i = 0; i < h; ++i) {
            for (int j = 0; j < w; ++j) {
                if (grid[i][j] == 0 && !(i == 0 && j == 0) && !(i == h-1 && j == w-1) && (std::rand() % 100 < 5)) {
                    grid[i][j] = 20;
                }
            }
        }
        
        // Place Speed Boosts (value 30)
        for (int i = 0; i < 5; ++i) {
             int rx = std::rand() % w;
             int ry = std::rand() % h;
             if (grid[ry][rx] == 0 && !(rx == 0 && ry == 0) && !(rx == w-1 && ry == h-1)) {
                 grid[ry][rx] = 30;
             }
        }
        
        // Place Ghost Mode items (value 40)
        for (int i = 0; i < 3; ++i) {
             int rx = std::rand() % w;
             int ry = std::rand() % h;
             if (grid[ry][rx] == 0 && !(rx == 0 && ry == 0) && !(rx == w-1 && ry == h-1)) {
                 grid[ry][rx] = 40;
             }
        }

        // Ensure start and end are open
        if (h > 0 && w > 0) {
            grid[0][0] = 0;
            grid[h-1][w-1] = 0;
            playerPos = QPoint(0, 0);
            player2Pos = QPoint(0, 0);
            
            // Place NPC at random valid spot
            do {
                npcPos = QPoint(std::rand() % w, std::rand() % h);
            } while (grid[npcPos.y()][npcPos.x()] != 0 || npcPos == playerPos);
        }

        renderMaze();
        statusBar->showMessage("Maze generated", 3000);
        npcTimer->start(std::rand() % 600 + 200);
    }

    void renderMaze() {
        int w = widthSpin->value();
        int h = heightSpin->value();
        bool isRainbow = (themeCombo->currentText() == "Rainbow");
        
        // If this was called from generateMaze, reset timer. If from solveMaze, keep it running.
        QString mazeText = "<pre>\n\n\n"; // Always use HTML for custom colors

        // Apply Theme
        QString style;
        switch(themeCombo->currentIndex()) {
            case 0: // Classic
                style = "QTextEdit { background-color: white; color: black; }";
                break;
            case 1: // Matrix
                style = "QTextEdit { background-color: black; color: #00FF00; }";
                break;
            case 2: // Fire
                style = "QTextEdit { background-color: black; color: #FF4500; }";
                break;
            case 3: // Ocean
                style = "QTextEdit { background-color: #E0F7FA; color: #01579B; }";
                break;
            case 4: // Neon
                style = "QTextEdit { background-color: #121212; color: #00FFFF; }";
                break;
            case 5: // Gold
                style = "QTextEdit { background-color: #101010; color: #FFD700; }";
                break;
            case 6: // Cyberpunk
                style = "QTextEdit { background-color: #000b1e; color: #ff007f; }";
                break;
            case 7: // Custom
                style = QString("QTextEdit { background-color: %1; color: %2; }")
                        .arg(customBgColor.name())
                        .arg(customTextColor.name());
                break;
            case 8: // Rainbow
                style = "QTextEdit { background-color: #101010; }";
                break;
        }
        displayArea->setStyleSheet(style);

        for (int i = 0; i < h; ++i) {
            for (int j = 0; j < w; ++j) {
                if (chkFogOfWar->isChecked()) {
                    double dx = j - playerPos.x();
                    double dy = i - playerPos.y();
                    if (dx*dx + dy*dy > 64.0) { // Radius 8 (8^2 = 64)
                        if (isRainbow) mazeText.append("<font color=\"#555555\">\u2592</font>");
                        else mazeText.append("\u2592");
                        continue;
                    }
                }

                if (j == playerPos.x() && i == playerPos.y()) {
                    // Player
                    mazeText.append(QString("<font color=\"%1\">%2</font>").arg(playerColor, playerSymbol));
                } else if (chkTwoPlayer->isChecked() && j == player2Pos.x() && i == player2Pos.y()) {
                    // Player 2
                    if (isRainbow) mazeText.append("<font color=\"#00FF00\">$</font>");
                    else mazeText.append("$");
                } else if (j == npcPos.x() && i == npcPos.y()) {
                    // NPC
                    if (isRainbow) mazeText.append("<font color=\"#FFA500\">&amp;</font>");
                    else mazeText.append("&amp;");
                } else if (chkTrail->isChecked() && trailGrid[i][j] > 0) {
                    // Trail
                    QString color = (trailGrid[i][j] == 1) ? playerColor : "#00FF00";
                    QString symbol = "~";
                    
                    if (isRainbow) mazeText.append(QString("<font color=\"%1\">%2</font>").arg(color, symbol));
                    else mazeText.append(symbol);
                } else if (solutionPath[i][j]) {
                    // Path
                    if (isRainbow) mazeText.append("<font color=\"#FF0000\">.</font>");
                    else mazeText.append(".");
                } else if (!bfsVisited.empty() && bfsVisited[i][j]) {
                    // Visited
                    if (isRainbow) mazeText.append("<font color=\"#555555\">.</font>");
                    else mazeText.append(",");
                } else if (grid[i][j] == 20) {
                    // Coin
                    if (isRainbow) mazeText.append("<font color=\"#FFFF00\">o</font>");
                    else mazeText.append("o");
                } else if (grid[i][j] == 30) {
                    // Speed Boost
                    if (isRainbow) mazeText.append("<font color=\"#00FFFF\">&gt;&gt;</font>");
                    else mazeText.append("&gt;&gt;");
                } else if (grid[i][j] == 40) {
                    // Ghost Mode
                    if (isRainbow) mazeText.append("<font color=\"#FFFFFF\">G</font>");
                    else mazeText.append("G");
                } else if (grid[i][j] > 0) {
                    // Wall
                    int randNo = grid[i][j];
                    if (isRainbow) {
                        QString color = QColor::fromHsv(std::rand() % 360, 255, 255).name();
                        mazeText.append(QString("<font color=\"%1\">%2</font>").arg(color, mazeChars[randNo]));
                    } else {
                        mazeText.append(mazeChars[grid[i][j]]);
                    }
                } else {
                    mazeText.append(mazeChars[0]); // 0 (Space)
                }
            }
            mazeText.append("\n");
        }
        
        mazeText.append("</pre>");
        displayArea->setHtml(mazeText);
        
        displayArea->selectAll();
        displayArea->setAlignment(Qt::AlignCenter);
        displayArea->moveCursor(QTextCursor::Start);
    }

    void solveMaze() {
        if (grid.empty()) return;
        solveTimer->stop();
        
        int h = grid.size();
        int w = grid[0].size();
        
        // Reset structures
        solutionPath.assign(h, std::vector<bool>(w, false));
        bfsVisited.assign(h, std::vector<bool>(w, false));
        bfsParent.assign(h, std::vector<QPoint>(w, QPoint(-1, -1)));
        
        std::queue<QPoint> empty;
        std::swap(bfsQueue, empty);
        
        bfsQueue.push(QPoint(0, 0));
        bfsVisited[0][0] = true;
        bfsEnd = QPoint(w - 1, h - 1);
        
        solveTimer->start(10); // Start animation (10ms per step)
    }

    void bfsStep() {
        if (bfsQueue.empty()) {
            solveTimer->stop();
            statusBar->showMessage("No path found!", 3000);
            return;
        }

        int dx[] = {0, 0, 1, -1};
        int dy[] = {1, -1, 0, 0};
        int w = grid[0].size();
        int h = grid.size();
        
        QPoint curr = bfsQueue.front();
        bfsQueue.pop();
            
        if (curr == bfsEnd) {
            solveTimer->stop();
            // Reconstruct path
            QPoint p = bfsEnd;
            int steps = 0;
            while (p != QPoint(-1, -1)) {
                solutionPath[p.y()][p.x()] = true;
                p = bfsParent[p.y()][p.x()];
                steps++;
            }
            renderMaze();
            statusBar->showMessage("Maze Solved!", 3000);
            QMessageBox::information(this, "Result", QString("Maze Solved!\nPath Length: %1 steps").arg(steps));
            return;
        }
            
        for (int i = 0; i < 4; ++i) {
            int nx = curr.x() + dx[i];
            int ny = curr.y() + dy[i];
                
            if (nx >= 0 && nx < w && ny >= 0 && ny < h && !bfsVisited[ny][nx] && (grid[ny][nx] == 0 || grid[ny][nx] == 20)) {
                bfsVisited[ny][nx] = true;
                bfsParent[ny][nx] = curr;
                bfsQueue.push(QPoint(nx, ny));
            }
        }
        renderMaze();
    }

    void moveNPC() {
        if (grid.empty()) return;
        
        int w = grid[0].size();
        int h = grid.size();
        int dx[] = {0, 0, 1, -1};
        int dy[] = {1, -1, 0, 0};
        
        std::vector<QPoint> validMoves;
        for (int i = 0; i < 4; ++i) {
            int nx = npcPos.x() + dx[i];
            int ny = npcPos.y() + dy[i];
            
            if (nx >= 0 && nx < w && ny >= 0 && ny < h && (grid[ny][nx] == 0 || grid[ny][nx] == 20)) {
                validMoves.push_back(QPoint(nx, ny));
            }
        }
        
        if (!validMoves.empty()) {
            npcPos = validMoves[std::rand() % validMoves.size()];
            
            if (npcPos == playerPos || (chkTwoPlayer->isChecked() && npcPos == player2Pos)) {
                if (npcPos == playerPos) {
                    score1 += 100;
                    handleVictory("Player 1 caught the shape! You Win!");
                } else {
                    score2 += 100;
                    handleVictory("Player 2 caught the shape! You Win!");
                }
                updateScoreLabel();
            } else {
                renderMaze();
            }
        }
        npcTimer->start(std::rand() % 600 + 200);
    }

    void activateSpeedBoost() {
        speedBoostActive = true;
        boostDurationTimer->start(5000); // 5 seconds
        statusBar->showMessage("Speed Boost Active! (Double Speed)", 5000);
        if (autoSearchTimer->isActive()) autoSearchTimer->setInterval(50);
    }

    void activateGhostMode() {
        ghostModeActive = true;
        ghostDurationTimer->start(5000); // 5 seconds
        statusBar->showMessage("Ghost Mode Active! (Walk through walls)", 5000);
    }

    void autoMovePlayer() {
        if (grid.empty()) return;
        
        int w = grid[0].size();
        int h = grid.size();
        
        // BFS to find shortest path to NPC
        std::queue<QPoint> q;
        q.push(playerPos);
        
        std::vector<std::vector<QPoint>> parent(h, std::vector<QPoint>(w, QPoint(-1, -1)));
        std::vector<std::vector<bool>> visited(h, std::vector<bool>(w, false));
        visited[playerPos.y()][playerPos.x()] = true;
        
        bool found = false;
        int dx[] = {0, 0, 1, -1};
        int dy[] = {1, -1, 0, 0};
        
        while (!q.empty()) {
            QPoint curr = q.front();
            q.pop();
            
            if (curr == npcPos) {
                found = true;
                break;
            }
            
            for (int i = 0; i < 4; ++i) {
                int nx = curr.x() + dx[i];
                int ny = curr.y() + dy[i];
                
                if (nx >= 0 && nx < w && ny >= 0 && ny < h && !visited[ny][nx] && 
                   (grid[ny][nx] == 0 || grid[ny][nx] == 20 || grid[ny][nx] == 30 || grid[ny][nx] == 40 || QPoint(nx, ny) == npcPos)) {
                    visited[ny][nx] = true;
                    parent[ny][nx] = curr;
                    q.push(QPoint(nx, ny));
                }
            }
        }
        
        if (found) {
            QPoint step = npcPos;
            while (parent[step.y()][step.x()] != playerPos && parent[step.y()][step.x()] != QPoint(-1, -1)) {
                step = parent[step.y()][step.x()];
            }
            
            // Simulate key press logic
            playerPos = step;
            trailGrid[playerPos.y()][playerPos.x()] = 1;
            
            if (playerPos == npcPos) {
                autoSearchTimer->stop();
                score1 += 100;
                updateScoreLabel();
                handleVictory("Auto-Search caught the shape! You Win!");
                return;
            }
            
            if (grid[playerPos.y()][playerPos.x()] == 20) {
                coinSound->play();
                score1 += 10;
                grid[playerPos.y()][playerPos.x()] = 0;
                updateScoreLabel();
            }
            else if (grid[playerPos.y()][playerPos.x()] == 30) {
                activateSpeedBoost();
                grid[playerPos.y()][playerPos.x()] = 0;
            }
            else if (grid[playerPos.y()][playerPos.x()] == 40) {
                activateGhostMode();
                grid[playerPos.y()][playerPos.x()] = 0;
            }
            
            if (speedBoostActive) autoSearchTimer->setInterval(50);
            else autoSearchTimer->setInterval(150);
            
            renderMaze();
        } else {
            autoSearchTimer->stop();
        }
    }

    void handleGameOver(QString msg) {
        renderMaze();
        npcTimer->stop();
        QMessageBox::critical(this, "Game Over", msg);
        resetPositions();
    }

    void handleVictory(QString msg) {
        renderMaze();
        npcTimer->stop();
        autoSearchTimer->stop();
        
        bool ok;
        QString name = QInputDialog::getText(this, "Victory!", 
            msg + QString("\nTime: %1s\nEnter name for leaderboard:").arg(elapsedSeconds), 
            QLineEdit::Normal, "Player", &ok);
            
        if (ok && !name.isEmpty()) {
            QSqlQuery q;
            q.prepare("INSERT INTO leaderboard (name, time) VALUES (:n, :t)");
            q.bindValue(":n", name);
            q.bindValue(":t", elapsedSeconds);
            q.exec();
        }
        
        elapsedSeconds = 0;
        resetPositions();
    }

    void resetPositions() {
        int w = grid[0].size();
        int h = grid.size();
        playerPos = QPoint(0, 0);
        player2Pos = QPoint(0, 0);
        do {
            npcPos = QPoint(std::rand() % w, std::rand() % h);
        } while (grid[npcPos.y()][npcPos.x()] != 0 || npcPos == playerPos);
        renderMaze();
        npcTimer->start(std::rand() % 600 + 200);
        autoSearchTimer->stop();
    }

    void updateScoreLabel() {
        if (chkTwoPlayer->isChecked()) {
            scoreLabel->setText(QString("P1: %1 | P2: %2").arg(score1).arg(score2));
        } else {
            scoreLabel->setText(QString("Score: %1").arg(score1));
        }
    }
};

int main(int argc, char *argv[]) {
    std::srand(std::time(0));
    QApplication app(argc, argv);
    MazeWindow window;
    window.show();
    return app.exec();
}