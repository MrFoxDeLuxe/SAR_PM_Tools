# pragma once

#include "PMToolsUI.h"
#include "PMTools.h"
#include <windows.h>
#include <thread>
#include <chrono>
#include <QMainWindow>
#include <QDir>
#include <QCheckBox>
#include <QSlider>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QtConcurrent/QtConcurrentRun>
#include <QFutureWatcher>
#include <string>
#include <tuple>
#include <fstream>
#include <functional>
#include <filesystem>

void PMToolsWindow::executeFunctionWithButtonsDisable(std::function<void()> func)
{
    disableAllButtons();
    auto* watcher = new QFutureWatcher<void>(this);
    connect(watcher, &QFutureWatcher<void>::finished, this, [this, watcher]() {
        enableAllButtons();
        watcher->deleteLater();
    });

    QFuture<void> future = QtConcurrent::run([this, func]() {
        func();
    });

    watcher->setFuture(future);
}

void PMToolsWindow::resetToDefault()
{
    ui->presetsComboBox->setCurrentIndex(0);
    setCheckboxesCheckedStatus(modifications_if_false, true);
    setCheckboxesCheckedStatus(modifications_if_true, false);

    setCheckboxesCheckedStatus(spawn_weapons_check_boxes_info, false);
    setCheckboxesCheckedStatus(spawn_items_check_boxes_info, false);

    ui->MBotsCB->setChecked(false);
    ui->MGodCB->setChecked(false);
    ui->infinityGiveItemsCB->setChecked(false);

    setSlidersValues(modification_slider_info_group, 10);
    setSlidersValues(weight_slider_info_group, 1);
    setSlidersValues(featured_weight_slider_info_group, 0);

    ui->messageBeforeStart->setText("");
}

void PMToolsWindow::disableAllButtons()
{
    QList<QPushButton*> all_push_buttons = ui->MainWidget->findChildren<QPushButton*>();
    for (QPushButton* button : all_push_buttons)
        button->setEnabled(false);
}

void PMToolsWindow::enableAllButtons()
{
    QList<QPushButton*> all_push_buttons = ui->MainWidget->findChildren<QPushButton*>();
    for (QPushButton* button : all_push_buttons)
        button->setEnabled(true);
}

void PMToolsWindow::connectLabelsToSliders(slider_info_group slider_info, bool devide_by_ten)
{
    size_t weight_info_size = slider_info.size();
    for (size_t i = 0; i < weight_info_size; i++)
    {
        QSlider* current_slider = std::get<QSlider*>(slider_info[i]);
        QLabel* current_label = std::get<QLabel*>(slider_info[i]);
        connect(current_slider, &QSlider::valueChanged, [current_slider, current_label, devide_by_ten]()
        {
            int value = current_slider->value();
            current_label->setText(QString::number(devide_by_ten ? (((float)value / 10.0f) + 0.0f) : value));
        });
    }
}

void PMToolsWindow::setCheckboxesCheckedStatus(PMToolsWindow::checkbox_pairs checkboxes, bool value)
{
    for (PMToolsWindow::checkbox_pair checkbox : checkboxes)
        checkbox.first->setChecked(value);
}

void PMToolsWindow::setSlidersValues(slider_info_group slider_infos, int value)
{
    for (std::tuple<QSlider*, QLabel*, std::string> slider_info : slider_infos)
        std::get<QSlider*>(slider_info)->setValue(value);
}

bool PMToolsWindow::itemCheckBoxesHaveOnlyFalseValues()
{
    for (PMToolsWindow::checkbox_pair weapon_info : spawn_weapons_check_boxes_info)
    {
        QCheckBox* current_check_box = weapon_info.first;
        if (current_check_box->isChecked())
            return false;
    }

    for (PMToolsWindow::checkbox_pair item_info : spawn_items_check_boxes_info)
    {
        QCheckBox* current_check_box = item_info.first;
        if (current_check_box->isChecked())
            return false;
    }
    return true;
}

bool PMToolsWindow::weightSlidersHaveOnlyDefaultValues()
{
    for (std::tuple<QSlider*, QLabel*, std::string> slider_info : weight_slider_info_group)
    {
        if (std::get<QSlider*>(slider_info)->value() != 1)
            return false;
    }

    for (std::tuple<QSlider*, QLabel*, std::string> slider_info : featured_weight_slider_info_group)
    {
        if (std::get<QSlider*>(slider_info)->value() != 0)
            return false;
    }
    return true;
}

void PMToolsWindow::typeSymbol(const WORD symbol)
{
    INPUT inputs[2] = {};

    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = symbol;

    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = symbol;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;

    SendInput(2, inputs, sizeof(INPUT));
    std::this_thread::sleep_for(std::chrono::milliseconds(70));
}

void PMToolsWindow::ctrlV()
{
    INPUT inputs[4] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_CONTROL;

    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = 'V';

    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = 'V';
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;

    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_CONTROL;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;

    SendInput(4, inputs, sizeof(INPUT));
    std::this_thread::sleep_for(std::chrono::milliseconds(70));
}

void PMToolsWindow::sendMessageInChat(const std::string& message)
{
    if (!OpenClipboard(nullptr)) return;

    EmptyClipboard();

    size_t message_size = message.size();
    HGLOBAL h_memory = GlobalAlloc(GMEM_MOVEABLE, message_size + 1);

    if (h_memory == nullptr) {
        CloseClipboard();
        return;
    }

    memcpy(GlobalLock(h_memory), message.c_str(), message_size + 1);
    GlobalUnlock(h_memory);
    SetClipboardData(CF_TEXT, h_memory);
    
    CloseClipboard();

    typeSymbol(VK_RETURN);
    ctrlV();
    typeSymbol(VK_RETURN);
}

void PMToolsWindow::sendCommandsInChatByCheckboxStatuses(checkbox_pairs checkboxes, bool if_status)
{
    for (PMToolsWindow::checkbox_pair modification : checkboxes)
    {
        if (modification.first->isChecked() == if_status)
            sendMessageInChat(modification.second);
    }
}

void PMToolsWindow::sendCommandsInChatBySliderValues(PMToolsWindow::slider_info_group slider_infos)
{
    for (std::tuple<QSlider*, QLabel*, std::string> slider_info : slider_infos)
    {
        std::string current_command = std::get<std::string>(slider_info);
        int current_slider_value = std::get<QSlider*>(slider_info)->value();
        std::string result_value;
        if (current_slider_value % 10 == 0)
            result_value = std::to_string(current_slider_value / 10);
        else
            result_value = std::to_string(current_slider_value / 10) + '.' + std::to_string(current_slider_value % 10);
        sendMessageInChat(current_command + ' ' + result_value);
    }
}

void PMToolsWindow::sendWeightCommandsInChat()
{
    sendMessageInChat("/weight all 0");

    PMToolsWindow::slider_info_group all_weight_slider_info_group = weight_slider_info_group;
    all_weight_slider_info_group.insert(all_weight_slider_info_group.end(), featured_weight_slider_info_group.begin(), featured_weight_slider_info_group.end());

    std::string current_command = "/weight";
    int counter = 0;
    for (std::tuple<QSlider*, QLabel*, std::string> weight_slider_info : all_weight_slider_info_group)
    {
        current_command += ' ' + std::get<std::string>(weight_slider_info) + ' ' + std::to_string(std::get<QSlider*>(weight_slider_info)->value());
        counter++;
        if ((counter % 5) == 0)
        {
            sendMessageInChat(current_command);
            current_command = "/weight";
            counter = 0;
        }
    }
    if (current_command != "/weight")
        sendMessageInChat(current_command);
}

void PMToolsWindow::sendCommandsForSpawnItems()
{
    for (PMToolsWindow::checkbox_pair weapon_info : spawn_weapons_check_boxes_info)
    {
        if (GetAsyncKeyState(VK_BACK) & 0x8000)
            break;
        QCheckBox* current_weapon_checkbox = weapon_info.first;
        std::string current_weapon_id = weapon_info.second;
        if (current_weapon_checkbox->isChecked())
        {
            sendMessageInChat("/gun" + current_weapon_id + " 4");
            sendMessageInChat("/ammo" + ammos[std::stoi(current_weapon_id)] + " 120");
        }
    }

    for (PMToolsWindow::checkbox_pair item_info : spawn_items_check_boxes_info)
    {
        if (GetAsyncKeyState(VK_BACK) & 0x8000)
            break;
        QCheckBox* current_item_checkbox = item_info.first;
        std::string current_item_command = item_info.second;
        if (current_item_checkbox->isChecked())
            sendMessageInChat(current_item_command);
    }
}

bool PMToolsWindow::executeQuestionMessageBox(const QString box_title, const QString box_content, const QString dont_show_cb_text, bool& dont_show_variable)
{
    QMessageBox messsage_box(this);
    messsage_box.setIcon(QMessageBox::Question);
    messsage_box.setWindowTitle(box_title);
    messsage_box.setText(box_content);
    messsage_box.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    messsage_box.setDefaultButton(QMessageBox::No);

    QCheckBox* dont_show_again_cb = new QCheckBox(dont_show_cb_text);
    messsage_box.setCheckBox(dont_show_again_cb);

    int messsage_box_reply = messsage_box.exec();

    if (messsage_box_reply == QMessageBox::Yes)
    {
        if (dont_show_again_cb->isChecked())
            dont_show_variable = true;
        return true;
    }

    else if (messsage_box_reply == QMessageBox::No)
    {
        if (dont_show_again_cb->isChecked())
            dont_show_variable = true;
        return false;
    }

    return false;
}

QString PMToolsWindow::stringToQString(const std::string& str)
{
    return QString::fromUtf8(str.data(), static_cast<int>(str.size()));
}

std::string PMToolsWindow::qstringToString(const QString& qstr)
{
    QByteArray qstr_byte_array = qstr.toUtf8();
    return std::string(qstr_byte_array.constData(), static_cast<size_t>(qstr_byte_array.size()));
}

QStringList PMToolsWindow::getSaveFiles()
{
    QStringList save_files_list;

    save_files_list.push_back("<default>");

    namespace fs = std::filesystem;

    if (fs::exists("presets") && fs::is_directory("presets")) {
        for (const fs::directory_entry& file : fs::directory_iterator("presets"))
        {
            QString current_file_name = stringToQString(file.path().stem().u8string());

            if (!current_file_name.isEmpty())
                save_files_list.push_back(current_file_name);
        }
    }

    return save_files_list;
}

bool PMToolsWindow::isInvalidFileName(const std::string_view& file_name)
{
    std::string_view invalid_symbols = "\\/:*?\"<>|";
    return file_name.find_first_of(invalid_symbols) != std::string_view::npos;
}

void PMToolsWindow::setPresetsComboBox(std::string default_text)
{
    QString last_text = ui->presetsComboBox->currentText();
    if (default_text != "") last_text = stringToQString(default_text);
    ui->presetsComboBox->clear();
    QStringList save_files_list = getSaveFiles();
    ui->presetsComboBox->addItems(save_files_list);
    if (last_text.size() > 0)
    {
        int last_text_index = ui->presetsComboBox->findText(last_text);
        if (last_text_index != -1)
            ui->presetsComboBox->setCurrentIndex(last_text_index);
    }
}

void PMToolsWindow::savePresetInFile(std::string save_file_name)
{
    QList<QCheckBox*> all_checkboxes = this->findChildren<QCheckBox*>();
    QList<QSlider*> all_sliders = this->findChildren<QSlider*>();

    std::string save_data;

    for (const QCheckBox* checkbox : all_checkboxes)
    {
        std::string checkbox_name = checkbox->objectName().toUtf8();
        std::string checkbox_status = std::to_string(checkbox->isChecked());

        if (checkbox_name != "sOnTopOfAllWindowsCB")
            save_data += checkbox_name + ": " + checkbox_status + "\n";
    }
    save_data += "\n";

    for (const QSlider* slider : all_sliders)
    {
        std::string slider_name = slider->objectName().toUtf8();
        std::string slider_value = std::to_string(slider->value());
        save_data += slider_name + ": " + slider_value + "\n";
    }

    save_data += "\n";
    save_data += "messageBeforeStart: " + qstringToString(ui->messageBeforeStart->toPlainText());

    namespace fs = std::filesystem;

    fs::create_directory("presets");
    std::filesystem::path save_file_path = std::filesystem::u8path("presets/" + save_file_name + ".txt");
    std::ofstream save_file(save_file_path);
    if (!save_file.is_open())
    {
        QMessageBox::warning(this, "Warning!", "Failed to create the preset file!");
        return;
    }
    save_file << save_data;
}