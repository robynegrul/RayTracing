#include "Tracey.h"

#include <mdspan>

int main()
{
    const size_t WIDTH = 1920;
    const size_t HEIGHT = 1080;
    const size_t SAMPLES = 128;

    auto scene = MakeRef<Scene>();
    auto camera = MakeRef<Camera>(WIDTH, HEIGHT);
    Renderer renderer(WIDTH, HEIGHT);

    scene->AddMaterials({
        { "Magenta", {
            .Albedo = { 1.0f, 0.0f, 1.0f },
            .Roughness = 0.5f
        } },
        { "Red", {
            .Albedo = { 1.0f, 0.0f, 0.0f },
            .Roughness = 0.2f
        } },
        { "Blue", {
            .Albedo = { 0.2f, 0.3f, 1.0f },
            .Roughness = 0.6f
        } },
        { "Yellow", {
            .Albedo = { 1.0, 0.9f, 0.5f },
            .Roughness = 1.0f,
            .EmissionColor = { 1.0f, 1.0f, 0.0f },
            .EmissionPower = 1.0f
        } },
        { "Green", {
            .Albedo = { 0.0f, 1.0f, 0.0f },
            .Roughness = 0.7f
        } },
        { "Cyan", {
            .Albedo = { 0.0f, 1.0f, 1.0f },
            .Roughness = 0.9f,
            .EmissionColor = { 0.0f, 1.0f, 1.0f },
            .EmissionPower = 0.7f
        } },
        { "Mirror", {
            .Albedo = { 1.0f, 1.0f, 1.0f },
            .Roughness = 0.0f
        } },
        { "EmissiveWhite", {
            .Albedo = { 1.0f, 1.0f, 1.0f },
            .Roughness = 1.0f,
            .EmissionColor = { 1.0f, 1.0f, 1.0f },
            .EmissionPower = 1.0f
        } },
        { "Random", {
            .Albedo = RandomGenerator::Vec3(),
            .Roughness = RandomGenerator::Float(),
            .EmissionColor = RandomGenerator::Vec3(),
            .EmissionPower = RandomGenerator::Float() * 5.0f
        } },
    });

    scene->AddObject(MakeRef<Sphere>(
        glm::vec3{ 0.0f },
        0.5f,
        scene->GetMaterialIndex("Magenta")
    ));

    scene->AddObject(MakeRef<Triangle>(
        glm::vec3{ 0.0f, -0.5f, 2.0f },
        glm::vec3{ 0.0f, 4.0f, -2.0f },
        glm::vec3{ 4.0f, 0.0f, 2.0f },
        glm::vec3{ -4.0f, 0.0f, 2.0f },
        scene->GetMaterialIndex("EmissiveWhite")
    ));

    scene->AddObject(MakeRef<Sphere>(
        glm::vec3{ -4.0f, 0.5f, -3.0f },
        1.0f,
        scene->GetMaterialIndex("Red")
    ));

    scene->AddObject(MakeRef<Sphere>(
        glm::vec3{ -6.0f, 2.2f, 3.0f },
        2.2f,
        scene->GetMaterialIndex("Random")
    ));

    scene->AddObject(MakeRef<Sphere>(
        glm::vec3{ 0.0f, -1000.5f, 0.0f },
        1000.0f,
        scene->GetMaterialIndex("Blue")
    ));

    scene->AddObject(MakeRef<Sphere>(
        glm::vec3{ -6.0f, 20.0f, -10.0f },
        10.0f,
        scene->GetMaterialIndex("Yellow")
    ));

    scene->AddObject(MakeRef<Sphere>(
        glm::vec3{ -2.0f, 0.5f, -8.0f} ,
        1.0f,
        scene->GetMaterialIndex("Green")
    ));

    scene->AddObject(MakeRef<Sphere>(
        glm::vec3{ 2.0f, 0.5f, -6.0f },
        1.0f,
        scene->GetMaterialIndex("Cyan")
    ));


    scene->AddObject(MakeRef<Sphere>(
        glm::vec3{ -8.0f, 1.5f, -10.0f },
        2.0f,
        scene->GetMaterialIndex("Mirror")
    ));

    camera->SetPosition({8.0f, 5.0f, -10.0f});
    camera->LookAt({-5.0f, 0.0f, -3.0f});

    renderer.BindScene(scene);
    renderer.BindCamera(camera);

    const auto start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < SAMPLES; ++i) {
        renderer.Render();
    }
    const auto end = std::chrono::high_resolution_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::println("Render time: {}ms. Average per sample: {}ms", duration, duration / SAMPLES);

    renderer.SaveImage();
    renderer.GetImage().ExportAsPPM("image.ppm");
    std::println("Render complete.");
    return 0;
}