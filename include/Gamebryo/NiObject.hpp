#pragma once
#include "Gamebryo/NiRefObject.hpp"

namespace CommonLib {

  class NiRTTI;
  class NiNode;
  class BSFadeNode;
  class BSMultiBoundNode;
  class NiGeometry;
  class NiTriBasedGeom;
  class NiTriStrips;
  class NiTriShape;
  class BSSegmentedTriShape;
  class BSResizableTriShape;
  class NiParticles;
  class NiLines;
  class bhkNiCollisionObject;
  class bhkBlendCollisionObject;
  class bhkRigidBody;
  class bhkLimitedHingeConstraint;
  class NiCloningProcess;
  class NiStream;
  class NiObjectGroup;
  class NiControllerManager;
  class BSNiBound;

  template <typename T>
  class NiTPrimitiveArray;

  class NiObject : public NiRefObject 
  {
    public:
    virtual ~NiObject();

    virtual const NiRTTI*              GetRTTI() const;
    virtual NiNode*                    IsNode();
    virtual BSFadeNode*                IsFadeNode();
    virtual BSMultiBoundNode*          IsMultiBoundNode();
    virtual NiGeometry*                IsGeometry();
    virtual NiTriBasedGeom*            IsTriBasedGeom();
    virtual NiTriStrips*               IsTriStrips();
    virtual NiTriShape*                IsTriShape();
    virtual BSSegmentedTriShape*       IsSegmentedTriShape();
    virtual BSResizableTriShape*       IsResizableTriShape();
    virtual NiParticles*               IsParticlesGeom();
    virtual NiLines*                   IsLinesGeom();
    virtual bhkNiCollisionObject*      IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject*   IsBhkBlendCollisionObject();
    virtual bhkRigidBody*              IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual NiObject*                  CreateClone(NiCloningProcess* arCloning);
    virtual void                       LoadBinary(NiStream* arStream);
    virtual void                       LinkObject(NiStream* arStream);
    virtual bool                       RegisterStreamables(NiStream* arStream);
    virtual void                       SaveBinary(NiStream* arStream);
    virtual bool                       IsEqual(NiObject* apObject);
    virtual void                       GetViewerStrings(NiTPrimitiveArray<char*>* arStrings);
    virtual void                       AddViewerStrings(NiTPrimitiveArray<char*>* arStrings);
    virtual void                       ProcessClone(NiCloningProcess* arCloning);
    virtual void                       PostLinkObject(NiStream* arStream);
    virtual bool                       StreamCanSkip();
    virtual const NiRTTI*              GetStreamableRTTI() const;
    virtual void                       SetBound(BSNiBound* apNewBound);
    virtual unsigned int               GetBlockAllocationSize() const;
    virtual NiObjectGroup*             GetGroup() const;
    virtual void                       SetGroup(NiObjectGroup* apGroup);
    virtual NiControllerManager*       IsNiControllerManager();
  };

  static_assert(sizeof(NiObject) == 0x8, "NiObject has wrong size");
  
} // namespace CommonLib
