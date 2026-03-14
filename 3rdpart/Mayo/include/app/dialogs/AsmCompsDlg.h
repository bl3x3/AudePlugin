#pragma once
#include <qdialog.h>
#include <map>
#include "gp_Vec.hxx"
#include "gp_Quaternion.hxx"

class ADEProduct;
class IntFeatPairGroup;
class IntFeatPairPrim;
class IntFeatPairUnit;
class IntFeatPairMulti;
class IntFeatPairArray;
class TopoDS_Shape;
class OCCAutoDesign;
class AutoDesign;
class QFile;
class TDF_Label;

struct saxEntPath;

namespace AudeX {
class GuiDocument;
struct OCCGeomInfo;

class AsmCompsDlg : public QDialog {
public:
    explicit AsmCompsDlg(QWidget* pa = nullptr);
    int init(GuiDocument* guiDoc);

    void runSimulate();
    std::shared_ptr<AutoDesign> getDesign() const;

private:
    void loadProduct();

    void runAssembly();

    void refreshTable();

    void buildUIFPTopRelations(const std::shared_ptr<IntFeatPairUnit>& iospUIFP);
    void buildCIFPTopRelations(const std::shared_ptr<IntFeatPairMulti>& iospCIFP);

    void GetIFPProps(std::shared_ptr<IntFeatPairGroup>& ispIFPGroup, const saxEntPath& iCompPath,
        const std::string& iCompName, const std::vector<std::pair<std::string, std::string>>& label_data_map);

    void GetCIFPProps(std::shared_ptr<IntFeatPairGroup>& ispIFPGroup, const saxEntPath& iCompPath, const std::string& iCompName,
        const std::vector<std::pair<std::string, std::string>>& label_data_map);

    void GetUIFPProps(std::shared_ptr<IntFeatPairGroup>& ispIFPGroup, const saxEntPath& iCompPath, const std::string& iCompName,
        const std::vector<std::pair<std::string, std::string>>& label_data_map);

    void GetBIFPProps(std::shared_ptr<IntFeatPairGroup>& ispIFPGroup, const saxEntPath& iCompPath, const std::string& iCompName,
        const std::vector<std::pair<std::string, std::string>>& label_data_map);

    void GetBIFPProps(std::shared_ptr<IntFeatPairPrim>& iospBIFP, const saxEntPath& iCompPath, const std::string& istrUid);

    void UpdateBIFPProps(int part_tree_node_id, int entity_id,
        std::shared_ptr<OCCGeomInfo> geom_info, std::shared_ptr<IntFeatPairPrim>& ispBIFP);

    gp_Vec aTransVec;
    gp_Quaternion aRotMat;

    bool _is_comfirm = false;
    GuiDocument* _guiDoc;
    std::shared_ptr<class Ui_AsmCompsDlg> ui;
    std::shared_ptr<ADEProduct> _product;
    std::shared_ptr<OCCAutoDesign> _auto_design;
    std::shared_ptr<TopoDS_Shape> _current_shape;
    std::vector<std::shared_ptr<TopoDS_Shape>> _current_toposhape_faces;
    std::map<std::string, TDF_Label> _part_labels;
};
}