#include "../../engine/UmbrellaRoot.h"

int main()
{
    Umbrella::UmbrellaRoot umbrellaToolsKit = {};

    umbrellaToolsKit.StartUp();

    umbrellaToolsKit.RenderWindow->BackendIntegration->SetWindowName("asset browser UmbrellaToolsKit 4");

    umbrellaToolsKit.Run();
    umbrellaToolsKit.ShutDown();

    return 0;
}
