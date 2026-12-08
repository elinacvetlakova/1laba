#include "minirt/minirt.h"
#include <cmath>
#include <iostream>
#include <omp.h> // Для OpenMP

using namespace minirt;

void initScene(Scene &scene) {
    
    Color red(1, 0, 0);
    Color green(0, 1, 0);
    Color blue(0, 0, 1);
    Color yellow(1, 1, 0);
    Color white(1, 1, 1);

    
    // 1-й аргумент - позиция, 2-й - радиус, 3-й - цвет
    scene.addSphere(Sphere(Point3D(0, 0, 5), 1.0, red));       // Центр
    scene.addSphere(Sphere(Point3D(2, 0, 6), 1.0, green));     // Справа
    scene.addSphere(Sphere(Point3D(-2, 0, 6), 1.0, blue));     // Слева
    scene.addSphere(Sphere(Point3D(0, 2, 7), 1.0, yellow));    // Сверху
    scene.addSphere(Sphere(Point3D(0, -2, 7), 1.0, white));    // Снизу

    // Свет (позиция и цвет)
    scene.addLight(PointLight(Point3D(-10, 10, -10), white));

    // Камера задается 6-ю аргументами: позиция (3), направление (3), угол обзора
    scene.setCamera(Camera(Point3D(0, 0, -20), Point3D(0, 0, 0)));
}

int main(int argc, char **argv) {
    int viewPlaneResolutionX = (argc > 1 ? std::stoi(argv[1]) : 1200);
    int viewPlaneResolutionY = (argc > 2 ? std::stoi(argv[2]) : 1200);
    int numOfSamples = (argc > 3 ? std::stoi(argv[3]) : 8);    

    Scene scene;
    initScene(scene);

    const double backgroundSizeX = 4;
    const double backgroundSizeY = 4;
    const double backgroundDistance = 15;

    const double viewPlaneDistance = 5;
    const double viewPlaneSizeX = backgroundSizeX * viewPlaneDistance / backgroundDistance;
    const double viewPlaneSizeY = backgroundSizeY * viewPlaneDistance / backgroundDistance;

    ViewPlane viewPlane {viewPlaneResolutionX, viewPlaneResolutionY,
                         viewPlaneSizeX, viewPlaneSizeY, viewPlaneDistance};

    Image image(viewPlaneResolutionX, viewPlaneResolutionY); 

    // Замер времени
    double start_time = omp_get_wtime();

    // ДИРЕКТИВА OPENMP
    #pragma omp parallel for collapse(2) schedule(guided, 16)
    for(int x = 0; x < viewPlaneResolutionX; x++) {
        for(int y = 0; y < viewPlaneResolutionY; y++) {
            const auto color = viewPlane.computePixel(scene, x, y, numOfSamples);
            image.set(x, y, color);
        }
    }

    double end_time = omp_get_wtime();
    std::cout << "Время рендеринга (OpenMP): " << (end_time - start_time) << " сек." << std::endl;

    image.saveJPEG("raytracing.jpg");

    return 0;
}