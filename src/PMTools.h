#pragma once

#include <Windows.h>
#include <QMainWindow>
#include <QCheckBox>
#include <QSlider>
#include <QPushButton>
#include <QLabel>
#include <string>
#include <string_view>
#include <tuple>
#include <functional>

namespace Ui {
    class MainWindow;
}

class PMToolsWindow : public QMainWindow
{
    Q_OBJECT

public:
    using push_buttons = std::vector<QPushButton*>;
    using checkbox_pair = std::pair<QCheckBox*, std::string>;
    using checkbox_pairs = std::vector<checkbox_pair>;
    using slider_info_group = std::vector<std::tuple<QSlider*, QLabel*, std::string>>;

    explicit PMToolsWindow(QWidget* parent = nullptr);
    ~PMToolsWindow();

private slots:
    void onStartButtonClicked();
    void onGiveGunsButtonClicked();
    void onSetAllZeroWeightsButtonClicked();
    void onSetAllOneWeightsButtonClicked();
    void onSetAllFiveWeightsButtonClicked();
    void onChangePresetButtonClicked();
    void onDeletePresetButtonClicked();
    void onSavePresetButtonClicked();

    void onPresetsComboBoxIndexChanged(int index);

private:
    Ui::MainWindow* ui;

    void executeFunctionWithButtonsDisable(std::function<void()> func);

    void resetToDefault();
    void disableAllButtons();
    void enableAllButtons();
    void connectLabelsToSliders(slider_info_group slider_infos, bool devide_by_ten = false);
    void setCheckboxesCheckedStatus(checkbox_pairs checkboxes, bool value);
    void setSlidersValues(slider_info_group slider_infos, int value);
    bool itemCheckBoxesHaveOnlyFalseValues();
    bool weightSlidersHaveOnlyDefaultValues();

    void typeSymbol(const WORD symbol);
    void ctrlV();
    void sendMessageInChat(const std::string& message);
    void sendCommandsInChatByCheckboxStatuses(checkbox_pairs checkboxes, bool if_status);
    void sendCommandsInChatBySliderValues(slider_info_group slider_infos);
    void sendWeightCommandsInChat();
    void sendCommandsForSpawnItems();
    bool executeQuestionMessageBox(const QString box_title, const QString box_content, const QString dont_show_cb_text, bool& dont_show_variable);

    QString stringToQString(const std::string& str);
    std::string qstringToString(const QString& qstr);
    QStringList getSaveFiles();
    bool isInvalidFileName(const std::string_view& file_name);
    void setPresetsComboBox(std::string default_text = "");
    void savePresetInFile(std::string save_file_name);

    bool dont_show_infinity_give_items_message_box;
    bool dont_show_first_start_message_box;

    checkbox_pairs modifications_if_false;
    checkbox_pairs modifications_if_true;
    slider_info_group modification_slider_info_group;
    slider_info_group weight_slider_info_group;
    slider_info_group featured_weight_slider_info_group;
    checkbox_pairs spawn_weapons_check_boxes_info;
    checkbox_pairs spawn_items_check_boxes_info;
    std::vector<std::string> ammos;
};