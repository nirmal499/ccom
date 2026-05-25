#include <ccom.hpp>

std::unique_ptr<ccom::ccom_process> ccom::ccom_process::create(std::string filename, std::string filename_out, std::uint32_t flags)
{
    std::ifstream input(filename);
    if(!input)
    {
        return nullptr;
    }

    std::ofstream output(filename_out);
    if(!output)
    {
        return nullptr;
    }

    auto process = std::unique_ptr<ccom::ccom_process>(new ccom::ccom_process());

    process->flags = flags;
    process->cfile.input = std::move(input);
    process->output = std::move(output);
    
    return process;
}