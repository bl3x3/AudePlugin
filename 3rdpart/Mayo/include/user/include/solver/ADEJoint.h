#pragma once

#include "ADEJointInfo.h"
#include "EntData.h"
#include <variant>
#include "ADEPoint.h"
#include "ADEVector.h"

class ADEPart;

/*Marker轴线*/
struct ADEJointAxisInfo {
    /*零件在装配体坐标系下的矩阵*/
    saxMatrix part_matrix;
    /*自由度轴线在零件坐标系下的位置*/
    saxAxis3d axis_in_part;
};

struct ADEJointData : public std::enable_shared_from_this<ADEJointData> {

    ADEJointType _joint_type = ADEJointType::Fixed;
    ADEJointDistanceType _joint_distance_type = ADEJointDistanceType::None;
    std::shared_ptr<ADEPart> left, right;
    int left_entity_id = 0, right_entity_id = 0;
    saxMatrix left_mark_matrix, right_mark_matrix;
    std::map<std::string, std::variant<int, double>> prop; //属性值,可以是角度,可以是距离,可以是...
};

class ADEJoint {
    friend class ADEJointFactory;
    std::shared_ptr<ADEJointData> _data;
    ADEJoint() : _data(nullptr) {}

    int init(const std::shared_ptr<ADEJointData> &data);

public:
    static std::string genJointName(const std::string &name1, const std::string &name2, int entity_id1 = 0, int entity_id2 = 0);

    ~ADEJoint() = default;

    std::shared_ptr<const ADEJointData> getData() const { return _data; }
    std::string getName() const;
    std::string getMarkerName(bool left) const;
    bool isGround() const { return ADEJointType::Fixed == _data->_joint_type; }

    ADEJointType getJointType() const {
        return _data->_joint_type;
    }

    saxMatrix getLeftMarkerMatrix() const {
        return _data->left_mark_matrix;
    }

    saxMatrix getRightMarkerMatrix() const {
        return _data->right_mark_matrix;
    }

    ADEJointDistanceType getJointDistanceType() const {
        return _data->_joint_distance_type;
    }

    const std::shared_ptr<const ADEPart> &getLeftPart() const {
        return reinterpret_cast<const std::shared_ptr<const ADEPart> &>(_data->left);
    }

    const std::shared_ptr<const ADEPart> &getRightPart() const {
        return reinterpret_cast<const std::shared_ptr<const ADEPart> &>(_data->right);
    }
};

class ADEJointFactory {
public:
    std::shared_ptr<ADEJoint> static CreateJoint(const std::shared_ptr<ADEJointData> &data) {
        std::shared_ptr<ADEJoint> joint(new ADEJoint());
        if (joint->init(data)) {
            return nullptr;
        }
        return joint;
    }
};