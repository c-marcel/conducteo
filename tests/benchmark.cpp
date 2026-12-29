#include <algorithm>
#include <chrono>
#include <clocale>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include <QApplication>

#include "model/Model.h"
#include "numeric/Mesh.h"

// Compute all c2d files of the given folders and print one CSV line per file.
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    std::setlocale(LC_NUMERIC, "C");   // Always use a dot as decimal separator.

    if (argc<2)
    {
        std::fprintf(stderr, "Usage: %s folder_or_file [...]\n", argv[0]);
        return 1;
    }

    // Get all c2d files.
    std::vector<std::filesystem::path> files;
    for (int i=1 ; i<argc ; i++)
    {
        const std::filesystem::path path=argv[i];
        if (std::filesystem::is_directory(path))
        {
            for (const auto &entry : std::filesystem::recursive_directory_iterator(path))
                if (entry.path().extension()==".c2d")
                    files.push_back(entry.path());
        }
        else if (std::filesystem::exists(path))
            files.push_back(path);
        else
            std::fprintf(stderr, "Not found: %s\n", path.string().c_str());
    }
    std::sort(files.begin(), files.end());

    double total=0.0;
    std::printf("file;cells;time_s;flux;psi\n");
    for (const std::filesystem::path &file : files)
    {
        std::ifstream stream(file, std::ios::binary);
        const std::string xml((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());

        try
        {
            Model model;
            model.fromXml(xml, 0);

            const auto start=std::chrono::steady_clock::now();
            model.compute(0, false);
            const std::chrono::duration<double> time=std::chrono::steady_clock::now()-start;
            total+=time.count();

            const size_t cells=model.mesh() ? model.mesh()->size() : 0;
            std::printf("%s;%zu;%.2f;%.8f;%.6f\n", file.string().c_str(), cells, time.count(), model.flux2d(), model.psiCoefficient());
        }
        catch (const std::exception &e)
        {
            std::printf("%s;error: %s\n", file.string().c_str(), e.what());
        }
        std::fflush(stdout);
    }

    std::fprintf(stderr, "%zu files, total: %.1f s\n", files.size(), total);
    return 0;
}
