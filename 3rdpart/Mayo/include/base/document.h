/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "application_ptr.h"
#include "document_ptr.h"
#include "document_tree_node.h"
#include "filepath.h"
#include "libtree.h"
#include "signal.h"
#include "xcaf.h"

#include <string>
#include <string_view>
#include <map>
namespace AudeX {

// Provides a data container, composed of labels and attributes
// It extends TDocStd_Document to provide an actualized model tree of its contents
// Entities are actually "root" data items
class Document : public TDocStd_Document {
public:
    using Identifier = int; // TODO alias TypedScalar<int, DocumentIdentifierTag>
    enum class Format {
        Binary,
        Xml,
    };

    Identifier identifier() const { return m_identifier; }

    const std::string& name() const;
    void setName(std::string_view name);

    const FilePath& filePath() const;
    void setFilePath(const FilePath& fp);

    static const char NameFormatBinary[];
    static const char NameFormatXml[];
    static const char* toNameFormat(Format format);

    static const char TypeName[];
    virtual const char* dynTypeName() const { return Document::TypeName; }

    bool isXCafDocument() const;
    XCaf& xcaf() { return m_xcaf; }
    const XCaf& xcaf() const { return m_xcaf; }

    TDF_Label rootLabel() const;
    bool isEntity(TreeNodeId nodeId);
    int entityCount() const;
    TDF_Label entityLabel(int index) const;
    TreeNodeId entityTreeNodeId(int index) const;
    DocumentTreeNode entityTreeNode(int index) const;

    const Tree<TDF_Label>& modelTree() const { return m_modelTree; }
    void rebuildModelTree();

    static DocumentPtr findFrom(const TDF_Label& label);

    // Creates general-purpose entity, not bound to a specific type
    TDF_Label newEntityLabel();

    // Creates entity bound to a BRep shape and registered as top-level into XCAFDoc_ShapeTool
    TDF_Label newEntityShapeLabel();

    //Assembly
    void appendAssemblyLabelToMap(const std::string& name, const TDF_Label& label) {
        m_assembly_labels[name] = label;
    }
    TDF_Label getAssemblyLabel(const std::string& name) const {
        auto it = m_assembly_labels.find(name);
        if (it != m_assembly_labels.end())
            return it->second;
        return {};
    }

    void clearAssemblyPartRefLabel() { m_assembly_part_ref_labels.clear(); }

    void appendAssemblyPartRefLabelToMap(const std::string& name, const TDF_Label& label) {
        m_assembly_part_ref_labels[name] = label;
    }
    TDF_Label getAssemblyPartRefLabelToMap(const std::string& name) const {
        auto it = m_assembly_part_ref_labels.find(name);
        if (it != m_assembly_part_ref_labels.end())
            return it->second;
        return {};
    }
    const std::map<std::string, TDF_Label> assemblyPartRefLabelMap() const { return m_assembly_part_ref_labels; }
    bool getLabels(TDF_LabelSequence* labels) const;
    bool getAssemblyLabels(const std::string& assembly_name, std::vector<TDF_Label>* labels);
    bool getShapes(std::vector<TopoDS_Shape>* shapes) const;
    bool getShape(const TDF_Label& L, TopoDS_Shape& S);
    TDF_Label addShape(const TopoDS_Shape& S, bool make_assembly);
    bool removeShape(const TDF_Label& L, const bool removeCompletely = true) const;

    bool getLoaction(const TDF_Label& L, gp_Vec& aTransVec, gp_Quaternion& aRotMat) const;
    bool translateShape(const TDF_Label& L, const gp_Trsf& tran);

    void addEntityTreeNode(const TDF_Label& label);
    void addEntityTreeNodeSequence(const TDF_LabelSequence& seqLabel);
    void destroyEntity(TreeNodeId entityTreeNodeId);

    void refreshTreeNode(const TDF_Label& label);

    // Signals
    Signal<const std::string&> signalNameChanged;
    Signal<const FilePath&> signalFilePathChanged;
    Signal<TreeNodeId> signalEntityAdded;
    Signal<TreeNodeId> signalEntityAboutToBeDestroyed;

public: // -- from TDocStd_Document
    void BeforeClose() override;
    void ChangeStorageFormat(const TCollection_ExtendedString& newStorageFormat) override;

    DEFINE_STANDARD_RTTI_INLINE(Document, TDocStd_Document)

private:
    Document(const ApplicationPtr& app);
    ~Document();

    friend class Application;
    class FormatBinaryRetrievalDriver;
    class FormatXmlRetrievalDriver;

    void initXCaf();
    void setIdentifier(Identifier ident) { m_identifier = ident; }
    TreeNodeId findEntity(const TDF_Label& label) const;
    bool containsLabel(const TDF_Label& label) const;

    ApplicationPtr m_app;
    Identifier m_identifier = -1;
    std::string m_name;
    FilePath m_filePath;
    XCaf m_xcaf;
    Tree<TDF_Label> m_modelTree;
    std::map<std::string, TDF_Label> m_assembly_labels;
    std::map<std::string, TDF_Label> m_assembly_part_ref_labels;
};

} // namespace AudeX
