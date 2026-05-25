#include <ccom.hpp>
#include <cstdio>   // fprintf, vfprintf, stderr
#include <cstdarg>  // va_list, va_start, va_end
#include <cstdlib>  // exit

ccom::compiler_error_code ccom::compile_file(std::string filename, std::string out_filename, std::uint32_t flags)
{
    auto ccom_process = ccom::ccom_process::create(std::move(filename), std::move(out_filename), flags);
    if(ccom_process == nullptr)
    {
        return ccom::compiler_error_code::CCOM_PROCESS_INPUT_ERROR;
    }

    /** ------------------------------------------------Perform Lexical Analysis--------------------------------------------------------------------- */
    auto lexer_process = ccom::lexer_process::create(std::move(ccom_process), 0);
    if(lexer_process == nullptr)
    {
        return ccom::compiler_error_code::LEXICAL_PROCESS_INPUT_ERROR;
    }
    
    if(ccom::lex(std::move(lexer_process)) != ccom::compiler_error_code::LEXICAL_ANALYSIS_ALL_OK)
    {
        return ccom::compiler_error_code::LEXICAL_ANALYSIS_FAILED;
    }
    /** -------------------------------------------------------------------------------------------------------------------------------------------- */

    return ccom::compiler_error_code::COMPILER_COMPILED_OK;
}

const char* ccom::error_code_to_string(ccom::compiler_error_code ec)
{
    switch(ec)
    {
        case ccom::compiler_error_code::COMPILER_COMPILED_OK: return "Everything compiled fine";
        case ccom::compiler_error_code::CCOM_PROCESS_INPUT_ERROR: return "CCom Process Input Error";
        case ccom::compiler_error_code::LEXICAL_ANALYSIS_ALL_OK: return "Lexical Analysis completed successfully";
        case ccom::compiler_error_code::LEXICAL_PROCESS_INPUT_ERROR: return "Lexical Process Input Error";
        case ccom::compiler_error_code::LEXICAL_ANALYSIS_FAILED: return "Lexical Anaylysis Failed";
        default: return "Unknown Error";
    }
}

/***

Use Case:

compiler_error(
    process,
    "Unexpected token '%s' and '%d'",
    token1->value
    token2->value
);

*/
void ccom::compiler_error(ccom::ccom_process* process, const char* msg, ...)
{
    va_list args;
    va_start(args, msg);
    std::vfprintf(stderr, msg, args);
    va_end(args);

    std::fprintf(stderr, " on line %i, col %i in file %s\n", process->position.line, process->position.col, process->position.filename);

    std::exit(-1);
}

void ccom::compiler_warning(ccom::ccom_process* process, const char* msg, ...)
{
    va_list args;
    va_start(args, msg);
    std::vfprintf(stderr, msg, args);
    va_end(args);

    std::fprintf(stderr, " on line %i, col %i in file %s\n", process->position.line, process->position.col, process->position.filename);
}
