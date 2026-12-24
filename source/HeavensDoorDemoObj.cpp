#include "HeavensDoorDemoObj.h"
#include "Game/Util/NerveUtil.h"
#include "Game/MapObj/MapObjActorInitInfo.h"
#include "Game/Util.h"
#include "Game/Util/DemoUtil.h"
#include "Game/Util/EffectUtil.h"
#include "Game/Util/LiveActorUtil.h"
#include "Game/Util/ObjUtil.h"
#include "Game/Util/SoundUtil.h"
extern "C" {
    StageEffect* __kAutoMap_80310960(LiveActor*, const char*); //tryStageEffectStart__Q22MR11StageEffectFP9LiveActorPCc=0x80310960

   
    StageEffect* __kAutoMap_803109D0(LiveActor*, const char*); //tryStageEffectMoving__Q22MR11StageEffectFP9LiveActorPCc=0x803109D0

   
    StageEffect* __kAutoMap_80310B70(LiveActor*, const char*); //tryStageEffectStop__Q22MR11StageEffectFP9LiveActorPCc=0x80310B70

};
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
    if (MapObjActor::isName("HeavensDoorInsideCage") || MapObjActor::isObjectName("HeavensDoorAppearStepA")) {
        info.setupProjmapMtx(false, false);
    }
    if (MapObjActor::isName("HeavensDoorAppearStepA")) {
        info.setupNerve(GET_NERVE(HeavensDoorDemoObj, HeavensDoorDemoObjNrvAppear));
    } else {
        info.setupNerve(GET_NERVE(HeavensDoorDemoObj, HeavensDoorDemoObjNrvWait));
    }
    MapObjActorUtil::setupInitInfoTypical(&info, mName);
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
        MR::tryStartAllAnim(this, "Appear");
        MR::StageEffect::tryStageEffectStart(this, mName);
        MR::StageEffect::shakeCameraMoving(this, mName);
        if (MapObjActor::isObjectName("HeavensDoorAppearStepA")) {
            MR::startStageBGM("MBGM_GALAXY_24", false);
            MR::startSubBGM("BGM_APPEAR_HD_TOWER", false);
        }
    }
    MR::StageEffect::tryStageEffectMoving(this, mName);
    if (MR::isBtkStopped(this)) {
        MR::StageEffect::tryStageEffectStop(this, mName);
        MR::StageEffect::stopShakingCameraMoving(this, mName);
        setNerve(GET_NERVE(HeavensDoorDemoObj, HeavensDoorDemoObjNrvWait));
    }
}

void HeavensDoorDemoObj::exeWait() {
    if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
        MR::startSound(this, "SE_OJ_LV_HD_INSIDE_SUN_WORK");
    }
}

void HeavensDoorDemoObj::exeVanish() {
    if (MR::isFirstStep(this)) {
        MR::tryStartAllAnim(this, "Move");
        if (MapObjActor::isObjectName("HeavensDoorInsideCage")) {
            MR::emitEffect(this, "Break");
        }
        MR::StageEffect::tryStageEffectStart(this, mName);
        if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
            MR::stopStageBGM(75);
        }
    }
    MR::StageEffect::tryStageEffectMoving(this, mName);
    if (MR::isBtkStopped(this)) {
        if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
            MR::startStageBGM("STM_STAR_EXIST_2", false);
        }
        MR::StageEffect::tryStageEffectStop(this, mName);
        MR::StageEffect::stopShakingCameraMoving(this, mName);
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
    MR::StageEffect::shakeCameraMoving(this, mName);
    _C4 = true;
}
