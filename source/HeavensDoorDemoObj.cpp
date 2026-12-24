#include "HeavensDoorDemoObj.h"
#include "StageEffectDataTable.h"
#include "Game/Util/NerveUtil.h"
#include "Game/MapObj/MapObjActorInitInfo.h"
#include "Game/Util.h"
#include "Game/Util/DemoUtil.h"
#include "Game/Util/EffectUtil.h"
#include "Game/Util/LiveActorUtil.h"
#include "Game/Util/ObjUtil.h"
#include "Game/Util/SoundUtil.h"
#define GET_NERVE(cls, nerve) (&Nrv##cls::nerve::sInstance)

namespace NrvHeavensDoorDemoObj {
    FULL_NERVE(HeavensDoorDemoObjNrvAppear, HeavensDoorDemoObj, Appear);
    FULL_NERVE(HeavensDoorDemoObjNrvWait, HeavensDoorDemoObj, Wait);
    FULL_NERVE(HeavensDoorDemoObjNrvVanish, HeavensDoorDemoObj, Vanish);
};  // namespace NrvHeavensDoorDemoObj

HeavensDoorDemoObj::HeavensDoorDemoObj(const char* pName) : MapObjActor(pName) {
    _C4 = false;
}

void HeavensDoorDemoObj::init(const JMapInfoIter& rIter) {
    MapObjActor::init(rIter);
    MapObjActorInitInfo info;
    MapObjActorUtil::setupInitInfoSimpleMapObj(&info);
    if (MapObjActor::isObjectName("HeavensDoorInsideCage") || MapObjActor::isObjectName("HeavensDoorAppearStepA")) {
        info.setupProjmapMtx(false, false);
    }
    if (MapObjActor::isObjectName("HeavensDoorAppearStepA")) {
        info.setupNerve(GET_NERVE(HeavensDoorDemoObj, HeavensDoorDemoObjNrvAppear));
    } else {
        info.setupNerve(GET_NERVE(HeavensDoorDemoObj, HeavensDoorDemoObjNrvWait));
    }
    MapObjActorUtil::setupInitInfoTypical(&info, mObjectName);
    MapObjActor::initialize(rIter, info);
    if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
        MR::registerDemoSimpleCastAll(this);
    }
    if (MR::isDemoCast(this, nullptr)) {
        MR::tryRegisterDemoActionNerve(this, GET_NERVE(HeavensDoorDemoObj, HeavensDoorDemoObjNrvVanish), nullptr);
        if (MapObjActor::isObjectName("HeavensDoorInsideCage")) {
            MR::tryRegisterDemoActionFunctor(this, MR::Functor(this, &HeavensDoorDemoObj::startInsideCageDemo), "ミニ太陽消失");
        }
    }
}

void HeavensDoorDemoObj::exeAppear() {
    if (MR::isFirstStep(this)) {
        MR::startAllAnim(this, "Appear");
        MR::StageEffect::tryStageEffectStart(this, mObjectName);
        MR::StageEffect::shakeCameraMoving(this, mObjectName);
        if (MapObjActor::isObjectName("HeavensDoorAppearStepA")) {
            MR::startStageBGM("MBGM_GALAXY_24", false);
            MR::startSubBGM("BGM_APPEAR_HD_TOWER", false);
        }
    }
    MR::StageEffect::tryStageEffectMoving(this, mObjectName);
    if (MR::isBtkStopped(this)) {
        MR::StageEffect::tryStageEffectStop(this, mObjectName);
        MR::StageEffect::stopShakingCameraMoving(this, mObjectName);
        setNerve(GET_NERVE(HeavensDoorDemoObj, HeavensDoorDemoObjNrvWait));
    }
}

void HeavensDoorDemoObj::exeWait() {
    if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
        MR::startLevelSound(this, "SE_OJ_LV_HD_INSIDE_SUN_WORK");
    }
}

void HeavensDoorDemoObj::exeVanish() {
    if (MR::isFirstStep(this)) {
        MR::startAllAnim(this, "Move");
        if (MapObjActor::isObjectName("HeavensDoorInsideCage")) {
            MR::emitEffect(this, "Break");
        }
        MR::StageEffect::tryStageEffectStart(this, mObjectName);
        if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
            MR::stopStageBGM(75);
        }
    }
    MR::StageEffect::tryStageEffectMoving(this, mObjectName);
    if (MR::isBtkStopped(this)) {
        if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
            MR::startStageBGM("STM_STAR_EXIST_2", false);
        }
        MR::StageEffect::tryStageEffectStop(this, mObjectName);
        MR::StageEffect::stopShakingCameraMoving(this, mObjectName);
        kill();
    }
}

void HeavensDoorDemoObj::kill() {
    _C4 = false;
    MapObjActor::kill();
}

void HeavensDoorDemoObj::control() {
    if (_C4) {
        MR::tryRumblePadWeak(this, 0);
    }
}

void HeavensDoorDemoObj::connectToScene(const MapObjActorInitInfo& info) {
    if (MapObjActor::isObjectName("HeavensDoorInsideCage")) {
        MR::connectToSceneIndirectMapObj(this);
    } else {
        MapObjActor::connectToScene(info);
    }
}

void HeavensDoorDemoObj::startInsideCageDemo() {
    MR::StageEffect::shakeCameraMoving(this, mObjectName);
    _C4 = true;
}
