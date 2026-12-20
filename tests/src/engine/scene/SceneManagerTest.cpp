#include "../../../../src/engine/scene/SceneManager.h"
#include "../../../../src/engine/UmbrellaRoot.h"
#include "../../../../src/engine/scene/Scene.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

TEST_CASE("Check if create a scene", "[CreateScene][Scene != null]")
{
    Umbrella::UmbrellaRoot* root = new Umbrella::UmbrellaRoot;
    root->StartUp();
    Umbrella::SceneManager sceneManager = {root};

    sceneManager.StartUp();

    REQUIRE(sceneManager.CreateScene() != nullptr);
    root->ShutDown();
}

TEST_CASE("Load Scene Check", "[LoadScene][IsSceneLoaded == true]")
{
    Umbrella::UmbrellaRoot* root = new Umbrella::UmbrellaRoot;
    root->StartUp();
    Umbrella::SceneManager sceneManager = {root};
    sceneManager.StartUp();
    Umbrella::Scene* scene = sceneManager.CreateScene();

    REQUIRE_FALSE(sceneManager.IsSceneLoaded(scene));

    sceneManager.LoadScene(scene);

    REQUIRE(sceneManager.IsSceneLoaded(scene));

    root->ShutDown();
}

TEST_CASE("unLoad Scene Check", "[UnloadScene][IsSceneLoaded == false]")
{
    Umbrella::UmbrellaRoot* root = new Umbrella::UmbrellaRoot;
    root->StartUp();
    Umbrella::SceneManager sceneManager = {root};

    sceneManager.StartUp();
    Umbrella::Scene* scene1 = sceneManager.CreateScene();
    Umbrella::Scene* scene2 = sceneManager.CreateScene();

    sceneManager.LoadScene(scene1);
    sceneManager.LoadScene(scene2);

    REQUIRE(sceneManager.IsSceneLoaded(scene1));

    sceneManager.UnloadScene(scene1);

    REQUIRE_FALSE(sceneManager.IsSceneLoaded(scene1));
    REQUIRE(sceneManager.IsSceneLoaded(scene2));

    sceneManager.ShutDown();

    REQUIRE_FALSE(sceneManager.IsSceneLoaded(scene2));
    root->ShutDown();
}
