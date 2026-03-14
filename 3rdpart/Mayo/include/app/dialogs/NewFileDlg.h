#pragma once
#include <qdialog.h>

namespace AudeX {
class Ui_NewFileDlg;
class NewFileDlg : public QDialog {
public:
    enum class FileType {
        COMPONENT,
        ASSEMBLY,
        DRAW,
    };
    explicit NewFileDlg(QWidget *parent = nullptr);
    bool isComfirm() const { return _is_comfirm; }
    FileType fileType() const { return _file_type; }
    QString getName() const;

private:
    bool _is_comfirm = false;
    FileType _file_type = FileType::COMPONENT;
    std::shared_ptr<Ui_NewFileDlg> ui;
};
}