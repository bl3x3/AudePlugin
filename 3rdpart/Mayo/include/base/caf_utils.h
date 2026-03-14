/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "occ_handle.h"
#include <Standard_Version.hxx>
#include <TCollection_AsciiString.hxx>
#include <TCollection_ExtendedString.hxx>
#include <TDF_Label.hxx>
#include <TDF_LabelSequence.hxx>

namespace AudeX {

// Provides helper functions for OpenCascade CAF related libraries
struct CafUtils {

    // Returns a string representation of tag list path to 'label'
    static const TCollection_AsciiString& labelTag(const TDF_Label& label);

    // Returns the name attribute(if any) attached to 'label'
    // Empty string is returned if no name attribute

    static const TCollection_ExtendedString& labelAttrStdName(const TDF_Label& label);
    static bool setLabelAttrStdName(TDF_Label& label, const std::string& name);

    static const TCollection_ExtendedString& labelInstName(const TDF_Label& label);
    static bool setLabelInstName(TDF_Label& label, const std::string& name);

    static const bool isAssemblyRoot(const TDF_Label& label);
    static const bool isPartRoot(const TDF_Label& label);

    static void setIFPData(TDF_Label& label, const std::string& IFPData);
    static bool getIFPData(TDF_Label& label, std::string* IFPData);



    // Is 'label' null or empty(ie no attributes)?
    static bool isNullOrEmpty(const TDF_Label& label);

    // Returns attribute of type 'AttributeType'(result may be null)?
    template<typename AttributeType>
    static OccHandle<AttributeType> findAttribute(const TDF_Label& label);

    // Is there an attribute of identifier 'attrGuid' attached to 'label'?
    static bool hasAttribute(const TDF_Label& label, const Standard_GUID& attrGuid);

    // Is there an attribute of type 'AttributeType' attached to 'label'?
    template<typename AttributeType> static bool hasAttribute(const TDF_Label& label);

    // Returns a TDF_LabelSequence object built from initializer list
    static TDF_LabelSequence makeLabelSequence(std::initializer_list<TDF_Label> listLabel);

};

} // namespace AudeX

#if OCC_VERSION_HEX < 0x070800
#include <TDF_LabelMapHasher.hxx>
namespace std {

// Specialization of C++11 std::hash<> functor for TDF_Label
template<> struct hash<TDF_Label> {
    inline size_t operator()(const TDF_Label& lbl) const {
        return TDF_LabelMapHasher::HashCode(lbl, INT_MAX);
    }
};

} // namespace std
#endif

// --
// -- Implementation
// --

namespace AudeX {

template<typename AttributeType>
OccHandle<AttributeType> CafUtils::findAttribute(const TDF_Label& label)
{
    OccHandle<AttributeType> attr;
    label.FindAttribute(AttributeType::GetID(), attr);
    return attr;
}

template<typename AttributeType>
bool CafUtils::hasAttribute(const TDF_Label& label)
{
    return hasAttribute(label, AttributeType::GetID());
}

} // namespace AudeX

