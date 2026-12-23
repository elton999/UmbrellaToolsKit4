#include "../../engine/UmbrellaRoot.h"
#include "BrowserAssetWindow.h"

int main()
{
    Umbrella::UmbrellaRoot umbrellaToolsKit = {};

    umbrellaToolsKit.StartUp();
    Umbrella::Scene* mainScene = umbrellaToolsKit.SceneManager->CreateScene();
    umbrellaToolsKit.SceneManager->LoadScene(mainScene);
    umbrellaToolsKit.RenderWindow->BackendIntegration->SetWindowName("asset browser UmbrellaToolsKit 4");

    GameObject* gameObject = mainScene->CreateGameObject();
    mainScene->AddGameObject(gameObject);

    mainScene->AddComponent<Asset::BrowserAssetWindow>(gameObject);

    umbrellaToolsKit.Run();
    umbrellaToolsKit.ShutDown();

    return 0;
}
