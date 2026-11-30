#pragma once
#include <cstdint>
#include <cstddef>
#include <cmath>
#include <functional>
#include <utility>
#include <type_traits>
#include <string>
#include <vector>
namespace JPH
{
using uint = unsigned int;
using uint8 = uint8_t;
using uint16 = uint16_t;
using uint32 = uint32_t;
using uint64 = uint64_t;
struct Any
{
    Any() {}
    template<class A0, class... A> Any(A0 &&, A &&...) {}
    template<class T> operator T() const { return T(); }
    template<class... A> Any operator()(A &&...) const { return Any(); }
    Any *operator->() { return this; }
    const Any *operator->() const { return this; }
    Any operator*() const { return Any(); }
    template<class T> Any &operator=(T &&) { return *this; }
};
struct Vec3
{
    float x = 0, y = 0, z = 0;
    Vec3() {}
    Vec3(float X, float Y, float Z) : x(X), y(Y), z(Z) {}
    float GetX() const { return x; }
    float GetY() const { return y; }
    float GetZ() const { return z; }
    float Length() const { return std::sqrt(x*x + y*y + z*z); }
    float LengthSq() const { return x*x + y*y + z*z; }
    float Dot(const Vec3 &o) const { return x*o.x + y*o.y + z*o.z; }
    Vec3 Normalized() const { float l = Length(); return l > 0 ? Vec3(x/l,y/l,z/l) : Vec3(); }
    Vec3 operator-() const { return Vec3(-x,-y,-z); }
    Vec3 operator+(const Vec3 &o) const { return Vec3(x+o.x, y+o.y, z+o.z); }
    Vec3 operator-(const Vec3 &o) const { return Vec3(x-o.x, y-o.y, z-o.z); }
    Vec3 operator*(float f) const { return Vec3(x*f, y*f, z*f); }
    static Vec3 sZero() { return Vec3(); }
    static Vec3 sAxisX() { return Vec3(1,0,0); }
    static Vec3 sAxisY() { return Vec3(0,1,0); }
    static Vec3 sAxisZ() { return Vec3(0,0,1); }
    static Vec3 sReplicate(float v) { return Vec3(v,v,v); }
};
using Vec3Arg = const Vec3;
using RVec3 = Vec3;
using RVec3Arg = const Vec3;
struct Quat
{
    float x = 0, y = 0, z = 0, w = 1;
    Quat() {}
    static Quat sIdentity() { return Quat(); }
    static Quat sRotation(Vec3Arg, float) { return Quat(); }
};
using QuatArg = const Quat;
struct Color { uint8 r = 0, g = 0, b = 0, a = 255; };
using ColorArg = const Color;
struct Plane { Vec3 mNormal; float mConstant = 0; Plane() {} Plane(Vec3Arg n, float c) : mNormal(n), mConstant(c) {} };
struct AABox { Vec3 mMin, mMax; AABox() {} AABox(Vec3Arg a, Vec3Arg b) : mMin(a), mMax(b) {} Vec3 GetSize() const { return mMax - mMin; } Vec3 GetCenter() const { return Vec3((mMin.x+mMax.x)*0.5f,(mMin.y+mMax.y)*0.5f,(mMin.z+mMax.z)*0.5f); } };
struct BodyID
{
    uint32 mID = 0xffffffff;
    BodyID() {}
    explicit BodyID(uint32 id) : mID(id) {}
    bool IsInvalid() const { return mID == 0xffffffff; }
    uint32 GetIndex() const { return mID; }
    bool operator==(const BodyID &o) const { return mID == o.mID; }
    bool operator!=(const BodyID &o) const { return mID != o.mID; }
};
struct SubShapeID { uint32 mValue = 0xffffffff; SubShapeID() {} bool IsEmpty() const { return mValue == 0xffffffff; } };
struct SubShapeIDPair { BodyID mBody1, mBody2; SubShapeID mSubShapeID1, mSubShapeID2; };
struct Shape;
struct TransformedShape { RVec3 mShapePositionCOM; Quat mShapeRotation; const Shape *mShape = nullptr; };
enum class EMotionType : uint8 { Static = 0, Kinematic, Dynamic };
enum class EActivation : uint8 { DontActivate = 0, Activate };
enum class EShapeSubType : uint8 { Sphere, Box, Capsule, Compound, StaticCompound, Convex, Mesh, HeightField };
enum class EAllowedDOFs : uint8 { All = 0, X = 1, Y = 2, Z = 4, TranslationX = 1, TranslationY = 2, TranslationZ = 4, RotationX = 8, RotationY = 16, RotationZ = 32 };
inline EAllowedDOFs operator|(EAllowedDOFs a, EAllowedDOFs b) { return static_cast<EAllowedDOFs>(static_cast<uint8>(a) | static_cast<uint8>(b)); }
inline EAllowedDOFs operator&(EAllowedDOFs a, EAllowedDOFs b) { return static_cast<EAllowedDOFs>(static_cast<uint8>(a) & static_cast<uint8>(b)); }
enum class ValidateResult : uint8 { AcceptAllContactsForThisBodyPair = 0, AcceptContact = 1, RejectContact = 2, RejectAllContactsForThisBodyPair = 3 };
static constexpr uint32 cMaxPhysicsJobs = 2048;
static constexpr uint32 cMaxPhysicsBarriers = 8;
struct ObjectLayer {
    uint16 mValue = 0;
    constexpr ObjectLayer() = default;
    constexpr ObjectLayer(uint16 v) : mValue(v) {}
    constexpr uint16 GetValue() const { return mValue; }
    constexpr operator uint16() const { return mValue; }
    constexpr bool operator==(const ObjectLayer &o) const { return mValue == o.mValue; }
    constexpr bool operator!=(const ObjectLayer &o) const { return mValue != o.mValue; }
};
struct BroadPhaseLayer
{
    uint8 mValue = 0;
    constexpr BroadPhaseLayer() = default;
    constexpr explicit BroadPhaseLayer(uint8 v) : mValue(v) {}
    constexpr uint8 GetValue() const { return mValue; }
    constexpr bool operator==(const BroadPhaseLayer &o) const { return mValue == o.mValue; }
    constexpr bool operator!=(const BroadPhaseLayer &o) const { return mValue != o.mValue; }
    using Type = uint8;
};
class Factory
{
public:
    static Factory *sInstance;
    static void sRegister() {}
    static void sUnregister() {}
};
inline Factory *Factory::sInstance = nullptr;
inline void RegisterDefaultAllocator() {}
inline void RegisterTypes() {}
inline void UnregisterTypes() {}
struct ShapeResult;
struct ShapeSettings {
    virtual ~ShapeSettings() {}
    using ShapeResult = JPH::ShapeResult;
    void SetEmbedded() {}
};
enum class EShapeType : uint8 { Convex = 0, Compound, Decorated, Mesh, HeightField, User1, User2, User3, User4 };
struct Shape {
    virtual ~Shape() {}
    EShapeSubType GetSubType() const { return EShapeSubType::Box; }
    EShapeType GetType() const { return EShapeType::Convex; }
    const Shape *GetSubShape(uint32) const { return nullptr; }
    uint32 GetSubShapeUserData(uint32) const { return 0; }
    AABox GetLocalBounds() const { return AABox(Vec3(-1,-1,-1), Vec3(1,1,1)); }
    TransformedShape GetSubShapeTransformedShape(const SubShapeID &, RVec3Arg, QuatArg, Vec3Arg, SubShapeID &) const { return TransformedShape(); }
};
struct ShapeResult {
    Shape *mShape = nullptr;
    bool HasError() const { return false; }
    std::string GetError() const { return ""; }
    Shape *Get() const { return mShape; }
    operator Shape*() const { return mShape; }
};
using ShapeRefC = const Shape *;
template<typename T> struct Ref { T* ptr=nullptr; Ref(){} Ref(T*p):ptr(p){} T* GetPtr() const { return ptr; } T* operator->() const { return ptr; } T& operator*() const { return *ptr; } operator bool() const { return ptr!=nullptr; } };
struct BoxShapeSettings : ShapeSettings
{
    Vec3 mHalfExtent;
    float mConvexRadius = 0.0f;
    BoxShapeSettings() {}
    BoxShapeSettings(Vec3Arg he, float cr=0.0f) : mHalfExtent(he), mConvexRadius(cr) {}
    ShapeResult Create() const { return ShapeResult(); }
};
struct BoxShape : Shape {};
struct CapsuleShapeSettings : ShapeSettings
{
    CapsuleShapeSettings() {}
    CapsuleShapeSettings(float, float) {}
    ShapeResult Create() const { return ShapeResult(); }
};
struct CapsuleShape : Shape {};
struct SubShapeSettings { Vec3 mPosition; Quat mRotation; const ShapeSettings *mShape=nullptr; uint32 mUserData=0; };
struct StaticCompoundShapeSettings : ShapeSettings
{
    std::vector<SubShapeSettings> mSubShapes;
    StaticCompoundShapeSettings() {}
    void AddShape(Vec3Arg p, QuatArg r, const ShapeSettings *s, uint32 u=0) { mSubShapes.push_back({p,r,s,u}); }
    ShapeResult Create() const { return ShapeResult(); }
};
struct CompoundShape : Shape { uint32 GetNumSubShapes() const { return 0; } const Shape *GetSubShape(uint32) const { return nullptr; } };
struct StaticCompoundShape : CompoundShape {};
struct BodyCreationSettings
{
    BodyCreationSettings() {}
    BodyCreationSettings(const ShapeSettings *, RVec3Arg, QuatArg, EMotionType, ObjectLayer) {}
    BodyCreationSettings(const Shape *, RVec3Arg, QuatArg, EMotionType, ObjectLayer) {}
    EMotionType mMotionType = EMotionType::Static;
    ObjectLayer mObjectLayer;
    EAllowedDOFs mAllowedDOFs = EAllowedDOFs::All;
    bool mAllowSleeping = true;
    bool mIsSensor = false;
    bool mEnhancedInternalEdgeRemoval = false;
    float mGravityFactor = 1.0f;
    float mFriction = 0.2f;
    float mLinearDamping = 0.05f;
    float mMass = 1.0f;
    float mMaxSlopeAngle = 0.0f;
    Vec3 mLinearVelocity;
    Shape *mShape = nullptr;
    void SetEmbedded() {}
};
class Body
{
public:
    BodyID GetID() const { return BodyID(); }
    Vec3 GetPosition() const { return Vec3(); }
    RVec3 GetCenterOfMassPosition() const { return Vec3(); }
    Quat GetRotation() const { return Quat(); }
    Vec3 GetLinearVelocity() const { return Vec3(); }
    const Shape *GetShape() const { return nullptr; }
    EMotionType GetMotionType() const { return EMotionType::Static; }
    ObjectLayer GetObjectLayer() const { return ObjectLayer(); }
    bool IsActive() const { return false; }
    bool IsSensor() const { return false; }
    void SetAllowSleeping(bool) {}
    void SetLinearVelocity(Vec3Arg) {}
    void SetPosition(Vec3Arg) {}
    void SetMotionType(EMotionType, EActivation = EActivation::Activate) {}
    void SetGravityFactor(float) {}
    void SetObjectLayer(ObjectLayer) {}
    void SetUserData(uint64) {}
    uint64 GetUserData() const { return 0; }
    void AddRef() {}
    void Release() {}
};
class BodyInterface
{
public:
    Body *CreateBody(const BodyCreationSettings &) { return nullptr; }
    void DestroyBody(const BodyID &) {}
    void AddBody(const BodyID &, EActivation = EActivation::Activate) {}
    BodyID CreateAndAddBody(const BodyCreationSettings &, EActivation = EActivation::Activate) { return BodyID(); }
    void RemoveBody(const BodyID &) {}
    Body *GetBody(const BodyID &) { return nullptr; }
    Vec3 GetPosition(const BodyID &) const { return Vec3(); }
    Vec3 GetLinearVelocity(const BodyID &) const { return Vec3(); }
    void SetPosition(const BodyID &, RVec3Arg, EActivation = EActivation::Activate) {}
    void SetLinearVelocity(const BodyID &, Vec3Arg) {}
    void SetMotionType(const BodyID &, EMotionType, EActivation = EActivation::Activate) {}
    void SetObjectLayer(const BodyID &, ObjectLayer) {}
    void SetGravityFactor(const BodyID &, float) {}
    const Shape *GetShape(const BodyID &) const { return nullptr; }
    void SetAllowSleeping(const BodyID &, bool) {}
};
class BodyLockInterface { public: BodyLockInterface() {} };
class BodyLockWrite { public: BodyLockWrite(BodyLockInterface &, const BodyID &) {} BodyLockWrite(const BodyLockInterface &, const BodyID &) {} Body &GetBody() const { static Body d; return d; } bool Succeeded() const { return true; } void ReleaseLock() {} };
class BodyLockRead { public: BodyLockRead(BodyLockInterface &, const BodyID &) {} BodyLockRead(const BodyLockInterface &, const BodyID &) {} const Body &GetBody() const { static Body d; return d; } bool Succeeded() const { return true; } void ReleaseLock() {} };
class BodyActivationListener
{
public:
    virtual ~BodyActivationListener() {}
    virtual void OnBodyActivated(const BodyID &, uint64) {}
    virtual void OnBodyDeactivated(const BodyID &, uint64) {}
};
struct CollideShapeResult { Vec3 mContactPointOn1, mContactPointOn2; Vec3 mPenetrationAxis; float mPenetrationDepth = 0; SubShapeID mSubShapeID1, mSubShapeID2; BodyID mBodyID2; };
struct ContactManifold { Vec3 mBaseOffset; Vec3 mWorldSpaceNormal; float mPenetrationDepth = 0; SubShapeID mSubShapeID1, mSubShapeID2; BodyID mBodyID1, mBodyID2; };
struct ContactSettings { float mCombinedFriction = 0; float mCombinedRestitution = 0; float mInvMassScale1 = 1; float mInvMassScale2 = 1; float mInvInertiaScale1 = 1; float mInvInertiaScale2 = 1; bool mIsSensor = false; };
class ContactListener
{
public:
    virtual ~ContactListener() {}
    virtual ValidateResult OnContactValidate(const Body &, const Body &, RVec3Arg, const CollideShapeResult &) { return ValidateResult::AcceptAllContactsForThisBodyPair; }
    virtual void OnContactAdded(const Body &, const Body &, const ContactManifold &, ContactSettings &) {}
    virtual void OnContactPersisted(const Body &, const Body &, const ContactManifold &, ContactSettings &) {}
    virtual void OnContactRemoved(const SubShapeIDPair &) {}
};
class ObjectLayerPairFilter { public: virtual ~ObjectLayerPairFilter() {} virtual bool ShouldCollide(ObjectLayer, ObjectLayer) const { return true; } };
class BroadPhaseLayerInterface { public: virtual ~BroadPhaseLayerInterface() {} virtual uint GetNumBroadPhaseLayers() const { return 1; } virtual BroadPhaseLayer GetBroadPhaseLayer(ObjectLayer) const { return BroadPhaseLayer(0); } virtual const char *GetBroadPhaseLayerName(BroadPhaseLayer) const { return "Default"; } };
class ObjectVsBroadPhaseLayerFilter { public: virtual ~ObjectVsBroadPhaseLayerFilter() {} virtual bool ShouldCollide(ObjectLayer, BroadPhaseLayer) const { return true; } };
class TempAllocator;
class TempAllocatorImpl { public: TempAllocatorImpl(uint) {} };
class JobSystemThreadPool { public: JobSystemThreadPool(uint, uint, int = -1) {} };
class PhysicsSystem
{
public:
    PhysicsSystem() {}
    void Init(uint, uint, uint, uint, BroadPhaseLayerInterface &, ObjectVsBroadPhaseLayerFilter &, ObjectLayerPairFilter &) {}
    void Init(uint, uint, uint, uint, const BroadPhaseLayerInterface *, const ObjectVsBroadPhaseLayerFilter *, const ObjectLayerPairFilter *) {}
    void Update(float, int, TempAllocator *) {}
    void Update(float, int, TempAllocator *, void *) {}
    void Update(float, int, TempAllocatorImpl *, JobSystemThreadPool *) {}
    BodyInterface &GetBodyInterface() { return mBodyInterface; }
    const BodyInterface &GetBodyInterface() const { return mBodyInterface; }
    BodyLockInterface &GetBodyLockInterface() { return mLockInterface; }
    const BodyLockInterface &GetBodyLockInterface() const { return mLockInterface; }
    void SetContactListener(ContactListener *) {}
    void SetBodyActivationListener(BodyActivationListener *) {}
    uint GetNumBodies() const { return 0; }
    Vec3 GetGravity() const { return Vec3(0, -9.81f, 0); }
    const ObjectLayerPairFilter *GetDefaultLayerFilter() const { return nullptr; }
    const ObjectVsBroadPhaseLayerFilter *GetDefaultBroadPhaseLayerFilter() const { return nullptr; }
private:
    BodyInterface mBodyInterface;
    BodyLockInterface mLockInterface;
};
enum class EBackFaceMode : uint8 { IgnoreBackFaces = 0, CollideWithBackFaces };
struct CharacterBaseSettings {
    virtual ~CharacterBaseSettings() {}
    bool mEnhancedInternalEdgeRemoval = false;
    Shape *mShape = nullptr;
    ObjectLayer mLayer = ObjectLayer(0);
    float mMass = 1.0f;
    float mFriction = 0.2f;
    float mGravityFactor = 1.0f;
    float mMaxSlopeAngle = 0.0f;
    struct Plane mSupportingVolume;
    Vec3 mUp = Vec3(0,1,0);
    void SetEmbedded() {}
};
struct CharacterSettings : CharacterBaseSettings {};
struct CharacterVirtualSettings : CharacterBaseSettings {
    float mMaxStrength = 100.0f;
    float mPredictiveContactDistance = 0.1f;
    EBackFaceMode mBackFaceMode = EBackFaceMode::IgnoreBackFaces;
    float mCharacterPadding = 0.02f;
    float mPenetrationRecoverySpeed = 1.0f;
    float mCollisionTolerance = 0.001f;
    Shape *mInnerBodyShape = nullptr;
    ObjectLayer mInnerBodyLayer = ObjectLayer(0);
};
struct CharacterVirtual_ExtendedUpdateSettings {
    Vec3 mStickToFloorStepDown = Vec3(0,-0.5f,0);
    Vec3 mWalkStairsStepUp = Vec3(0,0.4f,0);
    float mWalkStairsMinStepForward = 0.02f;
    float mWalkStairsStepForwardTest = 0.15f;
    float mWalkStairsCosAngleForwardContact = 0.996f;
    Vec3 mWalkStairsStepDownExtra = Vec3();
};
class CharacterBase {
public:
    virtual ~CharacterBase() {}
    virtual Vec3 GetPosition() const { return Vec3(); }
    virtual Vec3 GetLinearVelocity() const { return Vec3(); }
    virtual void SetLinearVelocity(Vec3Arg) {}
    virtual void SetPosition(RVec3Arg) {}
    virtual bool IsSupported() const { return false; }
    virtual Vec3 GetGroundNormal() const { return Vec3(0,1,0); }
    virtual BodyID GetGroundBodyID() const { return BodyID(); }
    virtual Vec3 GetUp() const { return Vec3(0,1,0); }
    virtual const Shape *GetShape() const { return nullptr; }
};
class Character : public CharacterBase
{
public:
    Character(const CharacterSettings *, RVec3Arg = Vec3(), QuatArg = Quat(), uint64 = 0, PhysicsSystem * = nullptr) {}
    BodyID GetBodyID() const { return BodyID(); }
    void PostSimulation(float) {}
    void AddToPhysicsSystem(EActivation = EActivation::Activate) {}
    void RemoveFromPhysicsSystem() {}
    void Release() {}
};
class CharacterVsCharacterCollisionSimple;
class CharacterVirtual : public CharacterBase
{
public:
    CharacterVirtual(const CharacterVirtualSettings *, RVec3Arg = Vec3(), QuatArg = Quat(), uint64 = 0, PhysicsSystem * = nullptr) {}
    void ExtendedUpdate(float, Vec3Arg, Vec3Arg, const CharacterVirtual_ExtendedUpdateSettings &, ObjectVsBroadPhaseLayerFilter &, ObjectLayerPairFilter &, void *, void *, TempAllocator &) {}
    void ExtendedUpdate(float, Vec3Arg, Vec3Arg, const CharacterVirtual_ExtendedUpdateSettings &, const ObjectVsBroadPhaseLayerFilter &, const ObjectLayerPairFilter &, void *, void *, TempAllocator &) {}
    void UpdateGroundVelocity() {}
    bool CanWalkStairs(Vec3Arg) const { return false; }
    bool WalkStairs(float, Vec3Arg, Vec3Arg, Vec3Arg, Vec3Arg, Vec3Arg, TempAllocator &) { return false; }
    void SetCharacterVsCharacterCollision(CharacterVsCharacterCollisionSimple *) {}
    void SetListener(void *) {}
    void Release() {}
};
class CharacterVsCharacterCollisionSimple : public Any { public: CharacterVsCharacterCollisionSimple() {} void Add(CharacterVirtual *) {} void Remove(CharacterVirtual *) {} };
class DebugRendererSimple { public: DebugRendererSimple() {} };
}
