/**
 * The Chain of Responsibility Pattern
 *
 * Use this pattern when you need to implement a series
 * of nested handlers.
 *
 * - Represent sequential checks as a chain of handlers
 * - Each handler handles the situation
 **/

#include <iostream>
#include <memory>
// #include <ranges>
#include <regex>
#include <string>
#include <vector>

namespace
{
    // Main validator interface
    class string_validator
    {
    public:
        virtual ~string_validator()                                                                = default;
        virtual std::shared_ptr<string_validator> set_next(std::shared_ptr<string_validator> next) = 0;

        virtual std::string validate(std::string)                                                  = 0;
    };

    // Base validator
    class base_validator : public string_validator
    {
    protected:
        std::shared_ptr<string_validator> next_validator = nullptr;

    public:
        virtual ~base_validator() = default;

        std::shared_ptr<string_validator> set_next(std::shared_ptr<string_validator> next) override
        {
            next_validator = next;
            return next;
        }

        std::string validate(std::string input) override
        {
            if (this->next_validator != nullptr)
            {
                return this->next_validator->validate(input);
            }

            return "Success! validation completed";
        }
    };

    /////////

    // Empty input validator
    class not_empty_validator : public base_validator
    {
    public:
        not_empty_validator() = default;

        std::string validate(std::string input) override
        {
            std::cout << "Checking if empty...\n";
            if (input.empty())
            {
                return "Please enter a value";
            }

            return base_validator::validate(input);
        }
    };

    // Input length validator
    class length_validator : public base_validator
    {
    public:
        explicit length_validator(int min_length)
            : min_length_(min_length) { };

        std::string validate(std::string input) override
        {
            std::cout << "Checking if length equals" << min_length_ << "...\n";

            if (input.length() < min_length_)
            {
                return "Please enter a value longer than " + std::to_string(min_length_);
            }

            return base_validator::validate(input);
        }

    private:
        int min_length_;
    };

    // Input regex validator
    class regex_validator : public base_validator
    {
    public:
        regex_validator(std::string pattern_name, std::string regex_string)
            : pattern_name_(std::move(pattern_name))
            , regex_string_(std::move(regex_string)) { };

        std::string validate(std::string input) override
        {
            std::cout << "Checking if input is a valid " << pattern_name_ << "...\n";

            if (!std::regex_match(input, std::regex(regex_string_)))
            {
                return "The value entered is not a valid " + pattern_name_;
            }

            return base_validator::validate(input);
        }

    private:
        std::string pattern_name_;
        std::string regex_string_;
    };

    bool in_vector(const std::string& value, const std::vector<std::string>& v)
    {
        return std::ranges::find(v.begin(), v.end(), value) != v.end();
    }

    class history_validator : public base_validator
    {
    public:
        explicit history_validator(std::vector<std::string> history_items)
            : history_items_(std::move(history_items)) { };

        std::string validate(std::string input) override
        {
            std::cout << "Checking if input is in history...\n";

            if (in_vector(input, history_items_))
            {
                return "Please enter a value that you haven't entered before";
            }

            return base_validator::validate(input);
        }

    private:
        std::vector<std::string> history_items_;
    };

} // namespace

int main(int argc, const char* argv[])
{
    const std::string              regex_pattern = "^\\w+([-+.']\\w+)*@\\w+([-.]\\w+)*\\.\\w+([-.]\\w+)*$";
    const std::vector<std::string> old_passwords = { "abc123", "123456", "hello" };

    const auto email_validator                   = std::make_shared<base_validator>();
    const auto empty_validator                   = std::make_shared<not_empty_validator>();
    const auto reg_validator                     = std::make_shared<regex_validator>("email address", regex_pattern);

    email_validator
        ->set_next(empty_validator)
        ->set_next(reg_validator);

    std::cout << "Checking Emails ---------------\n";

    std::cout << "Input: \n"
              << email_validator->validate("") << "\n\n";

    std::cout << "Input: Oliver\n"
              << email_validator->validate("Oliver") << "\n\n";

    std::cout << "Input: oliver@test.com\n"
              << email_validator->validate("oliver@test.com") << "\n\n";
}