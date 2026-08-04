/**
 * The Command Pattern
 *
 * Use this pattern to reduce coupling between classes
 * that call one another and make functionality more reusable
 * between similar classes.
 *
 * The command pattern represents events or changes that can occur
 * in our program as their own classes, which implement a common
 * command interface.
 */

#include <algorithm>
#include <iostream>
#include <memory>
#include <ranges>
#include <string>
#include <vector>

namespace
{
    class canvas
    {
    public:
        void add_shape(const std::string& shape)
        {
            shapes_.push_back(shape);
        }

        void clear_all()
        {
            shapes_.clear();
        }

        [[nodiscard]] std::vector<std::string> get_shapes() const
        {
            return shapes_;
        }

    private:
        std::vector<std::string> shapes_;
    };

    // Command interface
    class command
    {
    public:
        command()                              = default;
        virtual ~command()                     = default;

        command(const command&)                = default;
        command& operator=(const command&)     = default;
        command(command&&) noexcept            = default;
        command& operator=(command&&) noexcept = default;

        virtual void execute()                 = 0;
    };

    class button
    {
    public:
        explicit button(std::unique_ptr<command> command_ptr)
            : command_ptr_(std::move(command_ptr)) { };

        void click()
        {
            command_ptr_->execute();
        }

    private:
        std::unique_ptr<command> command_ptr_;
    };

    class add_shape_command : public command
    {
    public:
        add_shape_command(std::shared_ptr<canvas> canvas, std::string shape)
            : canvas_(std::move(canvas))
            , shape_(std::move(shape)) { };

        void execute() override
        {
            canvas_->add_shape(shape_);
        }

    private:
        std::shared_ptr<canvas> canvas_;
        std::string             shape_;
    };

    class clear_command : public command
    {
    public:
        explicit clear_command(std::shared_ptr<canvas> canvas)
            : canvas_(std::move(canvas)) { };

        void execute() override
        {
            canvas_->clear_all();
        }

    private:
        std::shared_ptr<canvas> canvas_;
    };

    std::string vector_to_string(const std::vector<std::string>& shapes)
    {
        std::string result;

        std::ranges::for_each(shapes, [&](const std::string& s)
            { result.append(s + ", "); });

        return result;
    }

} // namespace

int main([[maybe_unused]] int argc, [[maybe_unused]] const char* argv[])
{
    const auto canvas_ptr          = std::make_shared<canvas>();

    const auto add_triangle_button = std::make_unique<button>(std::make_unique<add_shape_command>(canvas_ptr, "triangle"));
    const auto add_square_button   = std::make_unique<button>(std::make_unique<add_shape_command>(canvas_ptr, "square"));
    const auto clear_button        = std::make_unique<button>(std::make_unique<clear_command>(canvas_ptr));

    add_triangle_button->click();
    std::cout << "Current canvas state: " << vector_to_string(canvas_ptr->get_shapes()) << "\n";
    add_square_button->click();
    add_square_button->click();
    add_triangle_button->click();
    std::cout << "Current canvas state: " << vector_to_string(canvas_ptr->get_shapes()) << "\n";
    clear_button->click();
    std::cout << "Current canvas state: " << vector_to_string(canvas_ptr->get_shapes()) << "\n";

    return 0;
}
