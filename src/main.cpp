#include <filesystem>
#include <iostream>

#include "Database.h"
#include "Demos.h"

int main()
{
    try
    {
        runComparisonDemo();

        const std::string file = "students.db";
        std::filesystem::remove(file);

        auto storage = createStorage(file);
        configureStorage(storage);

        seedTestData(storage);
        runModelDemo(storage);
        runRepositoryDemo(storage);
        runQueryDemo(storage);
        runTransactionDemo(storage);
        runWithoutTransactionDemo();
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Application error: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
