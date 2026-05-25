#include <ccom.hpp>

std::unique_ptr<ccom::lexer_process> ccom::lexer_process::create(std::unique_ptr<ccom_process> ccom_process, std::uintptr_t private_data)
{
    auto process = std::unique_ptr<ccom::lexer_process>(new ccom::lexer_process());
    
    process->ccom = std::move(ccom_process);
    process->private_data = private_data;

    return process;
}

int ccom::lexer_process::next_char()
{
    int c = ccom->cfile.input.get(); /** It advances the internal pointer */
    
    if(c == EOF)
    {
        return EOF;
    }

    if(c == '\n')
    {
        ccom->position.line += 1;
        ccom->position.col = 1;
    }

    ccom->position.col += 1; /** we are moving one character forward only when it is not EOF */

    return c;
}

int ccom::lexer_process::peek_char()
{
    int c = ccom->cfile.input.peek(); /** It not advances the internal pointer */
    return c;
}