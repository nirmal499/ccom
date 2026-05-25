#include <ccom.hpp>
#include <optional>

static struct ccom::lexer_process* g_lexer = nullptr;

static std::uint32_t read_uint32number()
{
    int c = g_lexer->peek_char();

    /** Read digits */
    std::string number_str = g_lexer->read_while([](int c){
        return std::isdigit(c);
    });

    return static_cast<std::uint32_t>(std::stoul(number_str));
}

static ccom::token token_make_uint32number(std::uint32_t number)
{
    ccom::token tk(ccom::token_type::TOKEN_TYPE_NUMBER, 0, number, g_lexer->ccom->position);
    return tk;
}

static ccom::token token_make_number()
{
    return token_make_uint32number(read_uint32number());
}

static void handle_whitespaces()
{
    if(!g_lexer->token_vec.empty())
    {
        g_lexer->token_vec.back().whitespace = true;
    }

    (void)g_lexer->read_while([](int c){
        return (c == ' ' || c == '\t');
    });
}

static std::optional<ccom::token> read_next_token()
{
    int c = g_lexer->peek_char();
    switch(c)
    {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9': /** '1', '2', .. => character literals are integral constants, promoted to `int` */
            {
                return token_make_number();
            }
        case ' ':
        case '\t':
            handle_whitespaces();
            return read_next_token(); /** This is will keep lexing in continuation */
        case EOF:
            // We have finished lexical analysis on the file
            return std::nullopt;
        default:
            ccom::compiler_error(g_lexer->ccom.get(),"Unexpected Token\n");
    }

    return std::nullopt;;
}

ccom::compiler_error_code ccom::lex(std::unique_ptr<ccom::lexer_process> process)
{
    process->current_expression_count = 0;
    // process->paretheses_buffer = nullptr;
    g_lexer = process.get();

    auto tk = read_next_token();
    while(tk.has_value())
    {
        g_lexer->token_vec.emplace_back(std::move(*tk));
        tk = read_next_token();
    }

    return ccom::compiler_error_code::LEXICAL_ANALYSIS_ALL_OK;
}