#ifndef CCOM_HPP
#define CCOM_HPP

#include <cstdint>
#include <string>
#include <fstream>
#include <memory>
#include <variant>
#include <vector>

namespace ccom
{
    enum class compiler_error_code : std::uint32_t
    {
        COMPILER_COMPILED_OK = 0,
        CCOM_PROCESS_INPUT_ERROR = 1,
        
        LEXICAL_ANALYSIS_ALL_OK = 3,
        LEXICAL_PROCESS_INPUT_ERROR = 4,
        LEXICAL_ANALYSIS_FAILED = 5
    };

    struct pos
    {
        uint32_t line{1};
        uint32_t col{1};
        const char* filename{nullptr};
    };

    enum class token_type
    {
        TOKEN_TYPE_IDENTIFIER,
        TOKEN_TYPE_KEYWORD,
        TOKEN_TYPE_OPERATOR,
        TOKEN_TYPE_SYMBOL,
        TOKEN_TYPE_NUMBER,
        TOKEN_TYPE_STRING,
        TOKEN_TYPE_COMMENT,
        TOKEN_TYPE_NEWLINE,
    };

    struct token
    {
        using token_value = std::variant<char, std::string, std::int32_t, std::uint32_t, std::uintptr_t>;
        
        token_type type;
        std::uint32_t flags;
        token_value value;
        /**
            True if their is whitespace between the token and the next token
        */
        bool whitespace{false};
        /**
            e.g (Hello World), (5+10+20)
        */
        const char* between_brackets{nullptr};
        pos position{}; /** Position of the token */

        token(token_type type, std::uint32_t flags, token_value value, pos position): type(type), flags(flags), value(std::move(value)), position(position) {}

        /*
            Disable copying
        */
        token(const token&) = delete;
        token& operator=(const token&) = delete;

        /*
            Enable moving
        */
        token(token&&) noexcept = default;
        token& operator=(token&&) noexcept = default;

        ~token() = default;
    };

    /** ---------------------------------------------------------------------------------------------------------------------------------------------- */

    /** Defined in ccom_process.cpp */
    struct ccom_process
    {
        std::uint32_t flags;
        
        pos position;
        struct input_file
        {
            std::ifstream input;
            std::string abs_path;
        } cfile;

        std::ofstream output;

        static std::unique_ptr<ccom_process> create(std::string filename, std::string filename_out, std::uint32_t flags);

        private:
            ccom_process() = default;
    };

    /** Defined in lexer_process.cpp */
    struct lexer_process
    {
        /**
            We are not using token* because that might cause too much allocation.
        */
        std::vector<token> token_vec;
        std::unique_ptr<ccom_process> ccom{nullptr};
        int current_expression_count;
        // paretheses_buffer is of type buffer*
        /**
            This will be private data that the lexer does not understand but the person using the lexer does understand.
        */
        std::uintptr_t private_data{0};

        int next_char();
        int peek_char();

        template<typename Predicate>
        std::string read_while(Predicate pred)
        {
            std::string result;

            while(true)
            {
                int c = peek_char(); /* We are receiving in `int` because EOF is -1, `char` can unsigned as per compiler */
                if(c == EOF || !pred(c)) /** Break if c is EOF or pred(c) is resulting in not true. */
                {
                    break;
                }

                result.push_back(static_cast<char>(c));
                next_char();
            }

            return result;
        }

        static std::unique_ptr<lexer_process> create(std::unique_ptr<ccom_process> ccom_process, std::uintptr_t private_data);

        private:
            lexer_process() = default;
    };

    /** Defined in lexer.cpp */
    compiler_error_code lex(std::unique_ptr<lexer_process>);

    /** Defined in ccom.cpp */
    compiler_error_code compile_file(std::string filename, std::string out_filename, std::uint32_t flags);
    const char* error_code_to_string(compiler_error_code ec);
    void compiler_error(ccom_process* process, const char* msg, ...);
    void compiler_warning(ccom_process* process, const char* msg, ...);
}
#endif