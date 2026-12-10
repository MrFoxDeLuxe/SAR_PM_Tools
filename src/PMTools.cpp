#include "PMTools.h"
#include "PMToolsUI.h"
#include "PMHelpMethods.h"

#include <QMessageBox>
#include <QFutureWatcher>
#include <QtConcurrent/QtConcurrent>
#include <fstream>
#include <filesystem>
#include <thread>
#include <chrono>
#include <windows.h>

PMToolsWindow::PMToolsWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    dont_show_infinity_give_items_message_box = false;
    dont_show_first_start_message_box = false;

    modifications_if_false = {
        { ui->MEmusCB, "/emus" },
        { ui->MHamballsCB, "/hamballs" },
        { ui->MUtilsCB, "/utils" },
        { ui->MAllItemsCB, "/allitems" },
        { ui->MGunsCB, "/guns" },
        { ui->MThrowablesCB, "/throwables" },
        { ui->MArmorsCB, "/armors" },
        { ui->MMolesCB, "/moles" },
        { ui->MPetsCB, "/pets" },
        { ui->MNightCB, "/day" },
        { ui->jumpRollsCB, "/noroll" }
    };

    modifications_if_true = {
        { ui->MNightCB, "/night" },
        { ui->MGasOffCB, "/gasoff" },
        { ui->MGasStartCB, "/gasstart" },
        { ui->MOnehitsCB, "/onehits" }
    };

    spawn_weapons_check_boxes_info = {
        {ui->pistolCB, "0"},
        {ui->dPistolCB, "1"},
        {ui->magnumCB, "2"},
        {ui->deagleCB, "3"},
        {ui->sPistolCB, "4"},
        {ui->shotgunCB, "5"},
        {ui->JAG7CB, "6"},
        {ui->SMGCB, "7"},
        {ui->thomasCB, "8"},
        {ui->AKCB, "9"},
        {ui->m16CB, "10"},
        {ui->dognaCB, "11"},
        {ui->dognaFliesCB, "12"},
        {ui->rifleCB, "13"},
        {ui->sniperCB, "14"},
        {ui->laserCB, "15"},
        {ui->XRAYCB, "16"},
        {ui->minigunCB, "17"},
        {ui->bowCB, "18"},
        {ui->launcherCB, "19"},
        {ui->BCGCB, "20"},
        {ui->blunderbussCB, "21"},
        {ui->bwokingLauncherCB, "22"},
        {ui->uziCB, "23"},
        {ui->dualziCB, "24"},
        {ui->bullpupCB, "25"}
    };

    spawn_items_check_boxes_info = {
        { ui->clawBootsCB, "/util0" },
        { ui->bananForkerCB, "/util1" },
        { ui->ninjaBootiesCB, "/util2" },
        { ui->snorkelCB, "/util3" },
        { ui->cupgradeCB, "/util4" },
        { ui->bandolierCB, "/util5" },
        { ui->SAWTapeCB, "/util6" },
        { ui->juicerCB, "/util7" },
        { ui->bananasCB, "/banana 10" },
        { ui->emuCB, "/emu" },
        { ui->hamballCB, "/hamball" },
        { ui->grenadesCB, "/nade 4" },
        { ui->skunkBombsCB, "/skunk 5" },
        { ui->catMinesCB, "/mine 4" },
        { ui->ziplinesCB, "/zip 4" }
    };

    ammos = {
        "0", "0", "2", "2", "0", "1", "1", "0", "0", "2", "2", "4", "4",
        "3", "3", "5", "5", "0", "4", "4", "4", "1", "4", "0", "0", "2"
    };

    modification_slider_info_group = {
        { ui->MGasSpeedSlider, ui->gasSpeedValueLabel, "/gasspeed" },
        { ui->MGasDmgSlider, ui->gasDmgValueLabel, "/gasdmg" },
        { ui->MBulletSpeedSlider, ui->bulletSpeedValueLabel, "/bulletspeed" },
        { ui->MDMGSlider, ui->dmgValueLabel, "/dmg" }
    };

    weight_slider_info_group = {
        { ui->pistolWeightSlider, ui->pistolWeightValueLabel, "gunpistol" },
        { ui->dPistolWeightSlider, ui->dPistolWeightValueLabel, "gundualpistol" },
        { ui->magnumWeightSlider, ui->magnumWeightValueLabel, "gunmagnum" },
        { ui->deagleWeightSlider, ui->deagleWeightValueLabel, "gundeagle" },
        { ui->sPistolWeightSlider, ui->sPistolWeightValueLabel, "gunsilencedpistol" },
        { ui->shotgunWeightSlider, ui->shotgunWeightValueLabel, "gunshotgun" },
        { ui->JAG7WeightSlider, ui->JAG7WeightValueLabel, "gunjag7" },
        { ui->SMGWeightSlider, ui->SMGWeightValueLabel, "gunsmg" },
        { ui->thomasWeightSlider, ui->thomasWeightValueLabel, "gunthomas" },
        { ui->AKWeightSlider, ui->AKWeightValueLabel, "gunak" },
        { ui->m16WeightSlider, ui->m16WeightValueLabel, "gunm16" },
        { ui->dognaWeightSlider, ui->dognaWeightValueLabel, "gundart" },
        { ui->dognaFliesWeightSlider, ui->dognaFliesWeightValueLabel, "gundartepic" },
        { ui->rifleWeightSlider, ui->rifleWeightValueLabel, "gunhuntingrifle" },
        { ui->sniperWeightSlider, ui->sniperWeightValueLabel, "gunsniper" },
        { ui->laserWeightSlider, ui->laserWeightValueLabel, "gunlaser" },
        { ui->minigunWeightSlider, ui->minigunWeightValueLabel, "gunminigun" },
        { ui->bowWeightSlider, ui->bowWeightValueLabel, "gunbow" },
        { ui->BCGWeightSlider, ui->BCGWeightValueLabel, "guncrossbow" },
        { ui->launcherWeightSlider, ui->launcherWeightValueLabel, "gunegglauncher" },
        { ui->uziWeightSlider, ui->uziWeightValueLabel, "gunuzi" },
        { ui->dualziWeightSlider, ui->dualziWeightValueLabel, "gundualuzi" },
        { ui->grenadeWeightSlider, ui->grenadeWeightValueLabel, "grenadefrag" },
        { ui->bananaWeightSlider, ui->bananaWeightValueLabel, "grenadebanana" },
        { ui->skunkWeightSlider, ui->skunkWeightValueLabel, "grenadeskunk" },
        { ui->catmineWeightSlider, ui->catmineWeightValueLabel, "grenadecatmine" },
        { ui->ziplineWeightSlider, ui->ziplineWeightValueLabel, "grenadezipline" }
    };

    featured_weight_slider_info_group = {
        { ui->XRAYWeightSlider, ui->XRAYWeightValueLabel, "gunlasersniper" },
        { ui->blunderbussWeightSlider, ui->blunderbussWeightValueLabel, "gunblunderbuss" },
        { ui->bwokingLauncherWeightSlider, ui->bwokingLauncherWeightValueLabel, "guncrossbowzombie" },
        { ui->bullpupWeightSlider, ui->bullpupWeightValueLabel, "gunburst" }
    };

    connectLabelsToSliders(modification_slider_info_group, true);
    connectLabelsToSliders(weight_slider_info_group, false);
    connectLabelsToSliders(featured_weight_slider_info_group, false);

    setPresetsComboBox();

    connect(ui->sOnTopOfAllWindowsCB, &QCheckBox::clicked, this, [this](bool checked) {
        setWindowFlag(Qt::WindowStaysOnTopHint, checked);
        show();
    });

    connect(ui->startButton, &QPushButton::clicked, this, &PMToolsWindow::onStartButtonClicked);
    connect(ui->giveGunsButton, &QPushButton::clicked, this, &PMToolsWindow::onGiveGunsButtonClicked);
    connect(ui->setAllZeroWeightsButton, &QPushButton::clicked, this, &PMToolsWindow::onSetAllZeroWeightsButtonClicked);
    connect(ui->setAllOneWeightsButton, &QPushButton::clicked, this, &PMToolsWindow::onSetAllOneWeightsButtonClicked);
    connect(ui->setAllFiveWeightsButton, &QPushButton::clicked, this, &PMToolsWindow::onSetAllFiveWeightsButtonClicked);
    connect(ui->changePresetButton, &QPushButton::clicked, this, &PMToolsWindow::onChangePresetButtonClicked);
    connect(ui->deletePresetButton, &QPushButton::clicked, this, &PMToolsWindow::onDeletePresetButtonClicked);
    connect(ui->savePresetButton, &QPushButton::clicked, this, &PMToolsWindow::onSavePresetButtonClicked);

    connect(ui->presetsComboBox, QOverload<int>::of(&QComboBox::activated), this, &PMToolsWindow::onPresetsComboBoxIndexChanged);
}

PMToolsWindow::~PMToolsWindow()
{
    delete ui;
}

void PMToolsWindow::onStartButtonClicked()
{
    if (!dont_show_first_start_message_box)
    {
        bool message_box_reply = executeQuestionMessageBox(
            "Warning!",
            "After launching, switch focus to the Super Animal Royale window or an open Notepad window. You only have 3 seconds!\n\nDo you want to continue?",
            "Don't show again for this session",
            dont_show_first_start_message_box
        );
        if (!message_box_reply) return;
    }

    executeFunctionWithButtonsDisable([this]() {
        std::this_thread::sleep_for(std::chrono::seconds(3));

        sendCommandsInChatByCheckboxStatuses(modifications_if_false, false);
        sendCommandsInChatByCheckboxStatuses(modifications_if_true, true);
        sendCommandsInChatBySliderValues(modification_slider_info_group);

        if (ui->MGodCB->isChecked())
            sendMessageInChat("/god 1");

        if (!weightSlidersHaveOnlyDefaultValues())
            sendWeightCommandsInChat();

        if (ui->MBotsCB->isChecked())
            sendMessageInChat("/start");
        else
            sendMessageInChat("/startp");
        
        QByteArray message_to_players_bytes = QTextCodec::codecForName("Windows-1251")->fromUnicode(ui->messageBeforeStart->toPlainText());
        std::string message_to_players(message_to_players_bytes.constData(), message_to_players_bytes.size());
        if (message_to_players.size() != 0)
            sendMessageInChat("/yell " + message_to_players);
    });
}

void PMToolsWindow::onGiveGunsButtonClicked()
{
    if (itemCheckBoxesHaveOnlyFalseValues())
    {
        QMessageBox::warning(this, "Warning!", "No spawn items were selected!");
        return;
    }

    if (!dont_show_first_start_message_box)
    {
        bool message_box_reply = executeQuestionMessageBox(
            "Warning!",
            "After launching, switch focus to the Super Animal Royale window or the opened Notepad window, you have only 3 seconds!\n\nDo you want to continue?",
            "Don't show again for this session",
            dont_show_first_start_message_box
        );
        
        if (!message_box_reply) return;
    }

    if (ui->infinityGiveItemsCB->isChecked())
    {
        if (!dont_show_infinity_give_items_message_box)
        {
            bool message_box_reply = executeQuestionMessageBox(
                "Warning!",
                "You are about to start infinite item spawning. You can stop the process only by holding the Backspace key! Make sure this key works properly.\n\nDo you want to continue?",
                "Don't show again for this session",
                dont_show_infinity_give_items_message_box
            );
            
            if (!message_box_reply) return;
        }

        executeFunctionWithButtonsDisable([this]() {
            std::this_thread::sleep_for(std::chrono::seconds(3));
            while ((GetAsyncKeyState(VK_BACK) & 0x8000) == 0)
                sendCommandsForSpawnItems();
        });
    }

    else
    {
        executeFunctionWithButtonsDisable([this]() {
            std::this_thread::sleep_for(std::chrono::seconds(3));
            sendCommandsForSpawnItems();
        });
    }
}

void PMToolsWindow::onSetAllZeroWeightsButtonClicked()
{
    if (ui->weigthsTabWidget->currentIndex() == 0)
        setSlidersValues(weight_slider_info_group, 0);
    else
        setSlidersValues(featured_weight_slider_info_group, 0);
}

void PMToolsWindow::onSetAllOneWeightsButtonClicked()
{
    if (ui->weigthsTabWidget->currentIndex() == 0)
        setSlidersValues(weight_slider_info_group, 1);
    else
        setSlidersValues(featured_weight_slider_info_group, 1);
}

void PMToolsWindow::onSetAllFiveWeightsButtonClicked()
{
    if (ui->weigthsTabWidget->currentIndex() == 0)
        setSlidersValues(weight_slider_info_group, 5);
    else
        setSlidersValues(featured_weight_slider_info_group, 5);
}

void PMToolsWindow::onChangePresetButtonClicked()
{
    std::string preset_file_name = qstringToString(ui->presetsComboBox->currentText());

    if (preset_file_name == "<default>")
    {
        QMessageBox::warning(this, "Warning!", "Please select an existing preset first!");
        return;
    }

    savePresetInFile(preset_file_name);
    setPresetsComboBox();
    QMessageBox::warning(this, "Success!", stringToQString("Preset '" + preset_file_name + "' has been updated!"));
}

void PMToolsWindow::onDeletePresetButtonClicked()
{
    std::string preset_file_name = qstringToString(ui->presetsComboBox->currentText());
    std::filesystem::path preset_file_path = std::filesystem::u8path("presets/" + preset_file_name + ".txt");

    if (preset_file_name == "<default>")
    {
        QMessageBox::warning(this, "Warning!", "Please select an existing preset first!");
        return;
    }

    else if (!std::filesystem::exists("presets"))
    {
        QMessageBox::warning(this, "Warning!", "The preset folder does not exist! Simply save any preset to create it.");
        setPresetsComboBox();
        return;
    }

    else if (!std::filesystem::exists(preset_file_path))
    {
        QMessageBox::warning(this, "Warning!", stringToQString("The preset file '" + preset_file_name + "' does not exist!"));
        setPresetsComboBox();
        return;
    }

    QMessageBox::StandardButton message_box_reply = QMessageBox::question(
        this,
        "Warning!",
        stringToQString("Are you sure you want to delete preset '" + preset_file_name + "'?"),
        QMessageBox::Yes | QMessageBox::No
    );

    if (message_box_reply == QMessageBox::No) return;

    std::filesystem::remove(preset_file_path);
    setPresetsComboBox();
    QMessageBox::warning(this, "Success!", stringToQString("Preset '" + preset_file_name + "' was deleted!"));
}

void PMToolsWindow::onSavePresetButtonClicked()
{
    std::string preset_file_name = qstringToString(ui->presetName->toPlainText());
    
    if (preset_file_name.size() < 1)
    {
        QMessageBox::warning(this, "Warning!", "Preset file name is empty!");
        return;
    }

    else if (preset_file_name.size() > 30)
    {
        QMessageBox::warning(this, "Warning!", "Preset file name is too long (max 30 characters)!");
        return;
    }

    else if (isInvalidFileName(preset_file_name))
    {
        QMessageBox::warning(this, "Warning!", "Preset file name is invalid!");
        return;
    }

    savePresetInFile(preset_file_name);
    setPresetsComboBox(preset_file_name);
    ui->presetName->setText("");
    QMessageBox::warning(this, "Success!", stringToQString("Preset '" + preset_file_name + "' was saved!"));
}

void PMToolsWindow::onPresetsComboBoxIndexChanged(int index)
{
    std::string preset_file_name = qstringToString(ui->presetsComboBox->currentText());
    
    if (preset_file_name == "<default>")
    {
        resetToDefault();
        return;
    }

    std::filesystem::path preset_file_path = std::filesystem::u8path("presets/" + preset_file_name + ".txt");
    std::ifstream file(preset_file_path);
    std::string line;

    while (std::getline(file, line) && line != "")
    {
        size_t space_index = line.find_first_of(' ');
        QString current_checkbox_name = stringToQString(line.substr(0, space_index - 1));
        int checkbox_state_value = std::stoi(line.substr(space_index + 1));

        QCheckBox* current_check_box = ui->MainWidget->findChild<QCheckBox*>(current_checkbox_name);
        if (current_check_box)
            current_check_box->setChecked(checkbox_state_value != 0);
    }

    while (std::getline(file, line) && line != "")
    {
        size_t space_index = line.find_first_of(' ');
        QString current_slider_name = stringToQString(line.substr(0, space_index - 1));
        int slider_value = std::stoi(line.substr(space_index + 1));

        QSlider* current_slider = ui->MainWidget->findChild<QSlider*>(current_slider_name);
        if (current_slider)
            current_slider->setValue(slider_value);
    }

    std::getline(file, line);
    size_t space_index = line.find_first_of(' ');
    QString message_to_players = stringToQString(line.substr(space_index + 1));
    ui->messageBeforeStart->setText(message_to_players);
}