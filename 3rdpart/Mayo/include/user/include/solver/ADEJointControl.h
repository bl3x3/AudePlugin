#pragma once
#include <vector>
#include <memory>
#include "ADEJoint.h"

class ADEJointControl {
    std::vector<std::shared_ptr<ADEJoint>> _joints;

public:
    ADEJointControl() = default;
    ~ADEJointControl() = default;

    void appendJoint(const std::shared_ptr<ADEJoint> &joint) {
        if (joint) {
            auto it = std::find_if(_joints.begin(), _joints.end(),
                [joint](const std::shared_ptr<ADEJoint> &right) -> bool {
                    return joint == right;
                });
            if (it == _joints.end())
                _joints.push_back(joint);
        }
    }
    void removeJoint(const std::shared_ptr<ADEJoint> &joint) {
        if (joint) {
            auto it = std::find_if(_joints.begin(), _joints.end(),
                [joint](const std::shared_ptr<ADEJoint> &right) -> bool {
                    return joint == right;
                });
            if (it != _joints.end())
                _joints.erase(it);
        }
    }
    std::vector<std::shared_ptr<ADEJoint>> getGroundJoints() const {
        std::vector<std::shared_ptr<ADEJoint>> ret;
        for (auto &i : _joints) {
            if (i->isGround())
                ret.emplace_back(i);
        }
        return ret;
    }
    std::vector<std::shared_ptr<ADEJoint>> getActivateJoints() const {
        std::vector<std::shared_ptr<ADEJoint>> ret;
        for (auto &i : _joints) {
            if (!i->isGround())
                ret.emplace_back(i);
        }
        return ret;
    }
};