#pragma once
#include <qdialog.h>
namespace AudeX {
class Ui_InsertComponentDlg;
class InsertComponentDlg : public QDialog {
public:
    struct FileInfo {
        QStringList file_paths;
        int instance_number;
    };

    explicit InsertComponentDlg(QWidget *parent = nullptr);
    bool isComfirm() const { return _is_comfirm; }
    QStringList getFilePaths() const;
    int getPartNumber() const;
    FileInfo getFileInfo() const;

private:
    bool _is_comfirm = false;
    std::shared_ptr<Ui_InsertComponentDlg> ui;
};
}

