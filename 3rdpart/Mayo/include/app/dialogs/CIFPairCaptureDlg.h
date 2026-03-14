/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include <QtWidgets/QDialog>
#include "signal.h"
#include "modelselection_utils.h"
#include "PartEntityTool.h"
#include <QTextStream.h>
#include "../base/document_ptr.h"

class IntFeatPairGroup;
class IntFeatPairPrim;
class IntFeatPairUnit;
class IntFeatPairMulti;
class IntFeatPairArray;
class TopoDS_Shape;
class QFile;
enum class eaxSemType;
struct saxEntPath;
namespace AudeX {
class GuiDocument;
struct OCCGeomInfo;
class CIFPairCaptureDlg : public QDialog {
public:
    CIFPairCaptureDlg(GuiDocument* guiDoc, QWidget* parent = nullptr);

    ~CIFPairCaptureDlg() = default;

    void reset();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    bool _is_clicked_ok = false;
    std::shared_ptr<IntFeatPairGroup> _IFPGroup; // 存储零件中的IFP Group
    std::shared_ptr<IntFeatPairArray>
        _IFPArray; // 当前构建中的IntFeatPairArray，在IntFeatPairArray构建完成前会一直存在
#define USE_IFP_FILE 0
#if USE_IFP_FILE
    std::shared_ptr<QFile> _file = nullptr;
    std::shared_ptr<QTextStream> _text_stream = nullptr;

    void outputFile() {
        if (_text_stream)
            *_text_stream << "\n";
    }
    template <typename T, typename... Args>
    void outputFile(T first, Args... rest) {
        if (_text_stream) {
            *_text_stream << first;
            if (sizeof...(rest) > 0)
                *_text_stream << ",";
            outputFile(rest...);
        }
    }
#else
    QString _IFPString;
    void outputFile() {
        _IFPString.append("\n");
    }
    template <typename T, typename... Args>
    void outputFile(const T& first,const Args&... rest) {
        _IFPString.append(first);
        if (sizeof...(rest) > 0)
            _IFPString.append(",");
        outputFile(rest...);
    }
#endif // 0

    /*零件状态下默认是1*/
    TDF_Label _part_label;
    PartTreeNodeID _current_part_tree_node_id = 1;
    std::shared_ptr<TopoDS_Shape> _current_shape;
    std::vector<std::shared_ptr<TopoDS_Shape>> _current_toposhape_faces;

    void saveIFPGroup();
    void loadIFPGroup();

    void connectSelectedFeatureChanged(bool on);
    void onTopoShapeSelectionChanged();

    std::shared_ptr<IntFeatPairArray> GetIFPArray(eaxSemType iIFPType, int isMatchWithArray);

    void appendCIFPNode(const std::shared_ptr<IntFeatPairMulti>& CIFP, DocumentPtr doc, const TDF_Label& parent);
    void appendUIFPNode(const std::shared_ptr<IntFeatPairUnit>& iospUIFP, DocumentPtr doc, const TDF_Label& parent);
    void appendBIFPNode(const std::shared_ptr<IntFeatPairPrim>& ispBIFP, DocumentPtr doc, const TDF_Label& parent);

    void buildUIFPTopRelations(const std::shared_ptr<IntFeatPairUnit>& iospUIFP);
    void buildCIFPTopRelations(const std::shared_ptr<IntFeatPairMulti>& iospCIFP);

    void buildBIFPToTable(const std::string& part_name, PartTreeNodeID tree_node_id,
        PartFeatureID entity_id, const TopoDS_Shape& shape);
    void UpdateBIFPProps(PartTreeNodeID part_tree_node_id, PartFeatureID entity_id,
        std::shared_ptr<OCCGeomInfo> geom_info, std::shared_ptr<IntFeatPairPrim>& ispBIFP);

    int SetIFPProps();
    int SetCIFPProps(const std::shared_ptr<IntFeatPairMulti>& ispCIFP);
    int SetUIFPProps(const std::shared_ptr<IntFeatPairUnit>& ispUIFP);
    int SetBIFPProps(const std::shared_ptr<IntFeatPairUnit>& ispUIFP);

    void GetIFPProps(std::shared_ptr<IntFeatPairGroup>& ispIFPGroup, const saxEntPath& iCompPath,
        const std::string& iCompName, const std::vector<std::pair<std::string, std::string>>& label_data_map);

    void GetCIFPProps(std::shared_ptr<IntFeatPairGroup>& ispIFPGroup, const saxEntPath& iCompPath, const std::string& iCompName,
        const std::vector<std::pair<std::string, std::string>>& label_data_map);

    void GetUIFPProps(std::shared_ptr<IntFeatPairGroup>& ispIFPGroup, const saxEntPath& iCompPath, const std::string& iCompName,
        const std::vector<std::pair<std::string, std::string>>& label_data_map);

    void GetBIFPProps(std::shared_ptr<IntFeatPairGroup>& ispIFPGroup, const saxEntPath& iCompPath, const std::string& iCompName,
        const std::vector<std::pair<std::string, std::string>>& label_data_map);

    void GetBIFPProps(std::shared_ptr<IntFeatPairPrim>& iospBIFP, const saxEntPath& iCompPath, const std::string& istrUid);

    GuiDocument* m_guiDoc = nullptr;

    SignalConnectionHandle m_connectSelectedFeatureChangedHandle;
    class QLineEdit* m_selectLineEdit = nullptr;
    modelselection_utils* m_modelselect = nullptr;
    SelectEntityType m_selEntityType = SelectEntityType::None;
    std::vector<GraphicsOwnerPtr> m_vecSelectedOwner;

    std::shared_ptr<class Ui_CIFPairCaptureDlg> ui;

    static int getBIFPCount() { return ++_BIFP_count; }
    static int getUIFPCount() { return ++_UIFP_count; }
    static int geCIFPCount() { return ++_CIFP_count; }
    static int _BIFP_count;
    static int _UIFP_count;
    static int _CIFP_count;
};

} // namespace AudeX
