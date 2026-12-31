#include "GameObject.h"

#include "Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h"
#include "Engine/Module/Scene/GameObject/CopiedPrefabGameObject/CopiedPrefabGameObject.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"
#include "Engine/Module/Scene/GameObject/SceneGameObject/SceneGameObject.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"
#include "Engine/Core/Physics/Physics.h"
#include "Engine/Module/Physics/BodyAssembler/Engine_Physics_BodyAssembler.h"

namespace
{
    // NOTE: .prefab が壊れているなどで Prefab の内容が読み込めていない場合は null を返し、エラーを記録する
    std::shared_ptr<NanamiEngine::Module::GameObject::PrefabGameObject> CatchPrefabContentForInstantiate(NanamiEngine::Module::Asset::PrefabGameObjectFile& prefab)
    {
        const auto content = prefab.Content();
        if (!content)
            NanamiEngine::Module::LogError("Instantiate: Prefab の内容が読み込まれていないため生成できません: " + prefab.GetContentPath());
        return content;
    }

    std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> CopyAsCloneForInstantiate(NanamiEngine::Module::GameObject::IGameObject& source)
    {
        auto copied = source.CopyForInstantiate();
        copied->SetName(copied->Name() + "(Clone)");
        return copied;
    }

    // NOTE: Body は複製の Awake 時に prefab の元の位置で作られるので、Transform を決めた後で合わせる
    void SyncPhysicsBodiesForInstantiate(NanamiEngine::Module::GameObject::IGameObject& instantiated)
    {
        NanamiEngine::Core::Application::ApplicationBase::Physics().Bodies().SyncTransforms(instantiated);
    }
}

std::weak_ptr<NanamiEngine::Scene::SceneGameObject> NanamiEngine::Scene::GameObject::Instantiate()
{
    const auto gameObject = std::make_shared<SceneGameObject>();
    std::weak_ptr weakGameObject = gameObject;
    gameObject->InitGameObject(std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>(), gameObject);
    NanamiEngine::Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(gameObject);
    return weakGameObject;
}

std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Scene::GameObject::Instantiate(NanamiEngine::Module::Asset::PrefabGameObjectFile& prefab,
    std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> parent)
{
    const auto content = CatchPrefabContentForInstantiate(prefab);
    if (!content)
        return {};

    auto copiedPrefab = CopyAsCloneForInstantiate(*content);
    Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(copiedPrefab);
    copiedPrefab->Transform().SetParent(parent);
    SyncPhysicsBodiesForInstantiate(*copiedPrefab);
    return copiedPrefab;
}

std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Scene::GameObject::Instantiate(NanamiEngine::Module::Asset::PrefabGameObjectFile& prefab,
    const glm::vec3 position)
{
    const auto content = CatchPrefabContentForInstantiate(prefab);
    if (!content)
        return {};

    auto copiedPrefab = CopyAsCloneForInstantiate(*content);
    copiedPrefab->Transform().SetWorldPos(position);
    Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(copiedPrefab);
    SyncPhysicsBodiesForInstantiate(*copiedPrefab);
    return copiedPrefab;
}

std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Scene::GameObject::Instantiate(std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile> prefab, const glm::vec3 position)
{
    const auto content = CatchPrefabContentForInstantiate(*prefab);
    if (!content)
        return {};

    auto copiedPrefab = CopyAsCloneForInstantiate(*content);
    copiedPrefab->Transform().SetWorldPos(position);
    NanamiEngine::Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(copiedPrefab);
    SyncPhysicsBodiesForInstantiate(*copiedPrefab);
    return copiedPrefab;
}

std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Scene::GameObject::Instantiate(
    const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject, const glm::vec3 position)
{
    auto copiedPrefab = CopyAsCloneForInstantiate(*gameObject);
    NanamiEngine::Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(copiedPrefab);
    copiedPrefab->Transform().SetWorldPos(position);
    SyncPhysicsBodiesForInstantiate(*copiedPrefab);
    return copiedPrefab;
}

std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Scene::GameObject::Instantiate(
    NanamiEngine::Module::GameObject::IGameObject& gameObject, const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& parent)
{
    auto copiedPrefab = CopyAsCloneForInstantiate(gameObject);
    Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(copiedPrefab);
    copiedPrefab->Transform().SetParent(parent);
    SyncPhysicsBodiesForInstantiate(*copiedPrefab);
    return copiedPrefab;
}

std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Scene::GameObject::Instantiate(
    NanamiEngine::Module::GameObject::IGameObject& gameObject, const glm::vec3 position)
{
    auto copiedPrefab = CopyAsCloneForInstantiate(gameObject);
    copiedPrefab->Transform().SetWorldPos(position);
    Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(copiedPrefab);
    SyncPhysicsBodiesForInstantiate(*copiedPrefab);
    return copiedPrefab;
}

std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Scene::GameObject::Instantiate(
    std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile> prefab, const glm::vec3 position, glm::quat rotation)
{
    const auto content = CatchPrefabContentForInstantiate(*prefab);
    if (!content)
        return {};

    auto copiedPrefab = CopyAsCloneForInstantiate(*content);
    copiedPrefab->Transform().SetWorldPos(position);
    copiedPrefab->Transform().SetWorldRot(rotation);

    NanamiEngine::Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(copiedPrefab);
    SyncPhysicsBodiesForInstantiate(*copiedPrefab);
    return copiedPrefab;
}

std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Scene::GameObject::Instantiate(
    NanamiEngine::Module::Asset::PrefabGameObjectFile& gameObject,
    const glm::vec3 position,
    const glm::quat rotation)
{
    const auto content = CatchPrefabContentForInstantiate(gameObject);
    if (!content)
        return {};

    auto copiedPrefab = CopyAsCloneForInstantiate(*content);
    copiedPrefab->Transform().SetWorldPos(position);
    copiedPrefab->Transform().SetWorldRot(rotation);

    Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(copiedPrefab);
    SyncPhysicsBodiesForInstantiate(*copiedPrefab);
    return copiedPrefab;
}

std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> NanamiEngine::Scene::GameObject::Instantiate(
    NanamiEngine::Module::GameObject::IGameObject& gameObject, const glm::vec3 position, const glm::quat rotation)
{
    auto copiedPrefab = CopyAsCloneForInstantiate(gameObject);
    copiedPrefab->Transform().SetWorldPos(position);
    copiedPrefab->Transform().SetWorldRot(rotation);

    Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(copiedPrefab);
    SyncPhysicsBodiesForInstantiate(*copiedPrefab);
    return copiedPrefab;
}

std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> Instantiate(
    const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject,
    const glm::vec3& position,
    const glm::quat& rotation)
{
    auto copiedPrefab = CopyAsCloneForInstantiate(*gameObject);
    copiedPrefab->Transform().SetWorldPos(position);
    copiedPrefab->Transform().SetWorldRot(rotation);

    NanamiEngine::Core::Application::ApplicationBase::GameWindow()->MainScene().AddGameObject(copiedPrefab);
    SyncPhysicsBodiesForInstantiate(*copiedPrefab);
    return copiedPrefab;
}
