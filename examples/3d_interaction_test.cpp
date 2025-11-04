#include <matplot/matplot.h>
#include <vector>
#include <cmath>

int main() {
    using namespace matplot;

    // Create a 3D surface plot
    std::vector<double> x = linspace(-5, 5, 100);
    std::vector<double> y = linspace(-5, 5, 100);
    auto z = meshgrid(x, y);
    z = transform(z, [](double x, double y) { return sin(sqrt(x*x + y*y)); });

    figure();
    surf(x, y, z);
    title("3D Surface Plot");
    xlabel("X");
    ylabel("Y");
    zlabel("Z");

    // Show the plot
    show();

    return 0;
}