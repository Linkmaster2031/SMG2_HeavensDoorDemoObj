#include "HeavensDoorDemoObj.h"
#include "Game/MapObj/MapObjActorInitInfo.h"
#include "Game/Util.h"
#include "Game/Util/ActorSwitchUtil.h"
#include "Game/Util/DemoUtil.h"
#include "Game/Util/EffectUtil.h"
#include "Game/Util/Functor.h"
#include "Game/Util/LiveActorUtil.h"
#include "Game/Util/ObjUtil.h"
#include "Game/Util/SoundUtil.h"

namespace NrvHeavensDoorDemoObj {
FULL_NERVE(HeavensDoorDemoObjNrvAppear, HeavensDoorDemoObj, Appear);
FULL_NERVE(HeavensDoorDemoObjNrvWait, HeavensDoorDemoObj, Wait);
FULL_NERVE(HeavensDoorDemoObjNrvVanish, HeavensDoorDemoObj, Vanish);
}; // namespace NrvHeavensDoorDemoObj

HeavensDoorDemoObj::HeavensDoorDemoObj(const char *pName) : MapObjActor(pName) {
  _C4 = false;
}

void HeavensDoorDemoObj::init(const JMapInfoIter &rIter) {
  MapObjActor::init(rIter);
  MapObjActorInitInfo info;
  MapObjActorUtil::setupInitInfoSimpleMapObj(&info);
  if (MapObjActor::isObjectName("HeavensDoorInsideCage") ||
      MapObjActor::isObjectName("HeavensDoorAppearStepA")) {
    info.setupProjmapMtx(false, false);
  }
  if (MapObjActor::isObjectName("HeavensDoorAppearStepA")) {
    info.setupNerve(
        &NrvHeavensDoorDemoObj::HeavensDoorDemoObjNrvAppear::sInstance);
  } else {
    info.setupNerve(
        &NrvHeavensDoorDemoObj::HeavensDoorDemoObjNrvWait::sInstance);
  }
  MapObjActorUtil::setupInitInfoTypical(&info, mName);
  MapObjActor::initialize(rIter, info);
  MR::registerDemoSimpleCastAll(this);

  if (MR::isDemoCast(this, nullptr)) {
    MR::tryRegisterDemoActionNerve(
        this, &NrvHeavensDoorDemoObj::HeavensDoorDemoObjNrvVanish::sInstance,
        nullptr);
    if (MapObjActor::isObjectName("HeavensDoorInsideCage")) {
      MR::tryRegisterDemoActionFunctor(
          this, MR::Functor(this, &HeavensDoorDemoObj::startInsideCageDemo),
          "ミニ太陽消失");
    }
  }
}

void HeavensDoorDemoObj::exeAppear() {
  if (MR::isFirstStep(this)) {
    MR::tryStartAllAnim(this, "Appear");
    tryStageEffectStart();
    shakeCameraMoving();
    if (MapObjActor::isObjectName("HeavensDoorAppearStepA")) {
      MR::startStageBGM("MBGM_GALAXY_24", false);
      MR::startSubBGM("BGM_APPEAR_HD_TOWER", false);
    }
  }
  if (MR::isBtkStopped(this)) {
    MR::stopShakingCamera(this);
    setNerve(&NrvHeavensDoorDemoObj::HeavensDoorDemoObjNrvWait::sInstance);
  }
}

void HeavensDoorDemoObj::exeWait() {
  if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
    MR::startLevelSound(this, "SE_OJ_LV_HD_INSIDE_SUN_WORK");
  }
}

void HeavensDoorDemoObj::exeVanish() {
  if (MR::isFirstStep(this)) {
    MR::tryStartAllAnim(this, "Move");
    if (MapObjActor::isObjectName("HeavensDoorInsideCage")) {
      MR::emitEffect(this, "Break");
    }
    tryStageEffectStart();
    if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
      MR::stopStageBGM(75);
    }
  }
  if (MR::isBtkStopped(this)) {
    if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
      MR::startStageBGM("STM_STAR_EXIST_2", false);
    }
    MR::stopShakingCamera(this);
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

void HeavensDoorDemoObj::connectToScene(const MapObjActorInitInfo &info) {
  if (MapObjActor::isObjectName("HeavensDoorInsideCage")) {
    MR::connectToSceneIndirectMapObj(this);
  } else {
    MapObjActor::connectToScene(info);
  }
}

void HeavensDoorDemoObj::startInsideCageDemo() {
  shakeCameraMoving();
  _C4 = true;
}

void HeavensDoorDemoObj::tryStageEffectStart() {
  if (MapObjActor::isObjectName("HeavensDoorInsideCage")) {
    MR::startSound(this, "SE_OJ_HD_INSIDE_CAGE_BREAK");
  } else if (MapObjActor::isObjectName("HeavensDoorInsidePlanetPartsA")) {
    MR::startSound(this, "SE_OJ_HD_INSIDE_SUN_OFF");
  } else {
    MR::startSound(this, "SE_OJ_HD_STEP_APPEAR");
  }
}

void HeavensDoorDemoObj::shakeCameraMoving() {
  if (MapObjActor::isObjectName("HeavensDoorInsideCage")) {
    MR::shakeCameraInfinity(this, 0.15f, 1.2f);
    MR::tryRumblePad(this, "弱", 0);
  }
}
