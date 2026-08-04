/**
 * The Mediator Pattern
 *
 * Use this pattern to reduce coupling between classes
 * that call one another and make functionality more reusable
 * between similar classes.
 *
 * Instead of having each class know about the other classes,
 * create a mediator object that manages all the relationships
 * between these classes.
 */

#include <iostream>
#include <string>

namespace
{
    class mediator
    {
    public:
        virtual void mediate(const std::string& event) = 0;
    };

    class InterfaceElement
    {
    protected:
        mediator*   mediator_ptr;
        std::string name;
        bool        isVisible = true;

    public:
        InterfaceElement(mediator* mdtr, std::string name, bool isVisible)
            : mediator_ptr(mdtr)
            , name(std::move(name))
            , isVisible(isVisible) { };

        void setVisibility(bool isVisible) { this->isVisible = isVisible; };

        std::string getDescription()
        {
            return isVisible
                ? name + " is visible"
                : name + " is NOT visible";
        }
    };

    class ButtonElement : public InterfaceElement
    {
    public:
        ButtonElement(mediator* mdtr, const std::string& name, bool isVisible)
            : InterfaceElement(mdtr, name, isVisible) { };
        virtual ~ButtonElement() { };

        virtual void click()
        {
            mediator_ptr->mediate(name + " clicked");
        }
    };

    class TextBox : public InterfaceElement
    {
        std::string textValue = "";

    public:
        TextBox(mediator* mdtr, const std::string& name, bool isVisible)
            : InterfaceElement(mdtr, name, isVisible) { };
        virtual ~TextBox() { };
        virtual void changeText(const std::string& newValue)
        {
            textValue = newValue;

            if (newValue.empty())
            {
                mediator_ptr->mediate(name + " is empty");
            }
            else
            {
                mediator_ptr->mediate(name + " is not empty");
            }
        };
    };

    class CheckBox : public InterfaceElement
    {
        bool isChecked = false;

    public:
        CheckBox(mediator* mdtr, const std::string& name, bool isVisible)
            : InterfaceElement(mdtr, name, isVisible) { };
        virtual ~CheckBox() { };
        virtual void setIsChecked(bool isChecked)
        {

            this->isChecked = isChecked;

            if (isChecked)
            {
                mediator_ptr->mediate(name + " is checked");
            }
            else
            {
                mediator_ptr->mediate(name + " is unchecked");
            }
        };
    };

    // ###################### START MEDIATOR ###############

    class user_interface : public mediator
    {
    public:
        user_interface()
        {
            name_textbox_        = new TextBox(this, "Name textbox", true);
            spouse_name_textbox_ = new TextBox(this, "Spouse's name textbox", false);
            is_married_checkbox_ = new CheckBox(this, "Is married checkbox", true);
            submit_button_       = new ButtonElement(this, "Submit button", false);
        };

        ~user_interface()
        {
            delete name_textbox_;
            delete spouse_name_textbox_;
            delete is_married_checkbox_;
            delete submit_button_;
        }

        void mediate(const std::string& event) override
        {
            std::cout << "Mediating event: " << event << "...\n";

            if (event == "Name textbox is empty")
            {
                submit_button_->setVisibility(false);
            }
            else if (event == "Name textbox is not empty")
            {
                submit_button_->setVisibility(true);
            }
            else if (event == "Is married checkbox is checked")
            {
                spouse_name_textbox_->setVisibility(true);
            }
            else if (event == "Is married checkbox is unchecked")
            {
                spouse_name_textbox_->setVisibility(false);
            }
            else if (event == "Submit button clicked")
            {
                std::cout << "Submitted!\n";
            }
            else
            {
                std::cout << "Unrecognized event!";
            }
        }

        TextBox*       get_name_textbox() { return name_textbox_; };
        CheckBox*      get_is_married_checkbox() { return is_married_checkbox_; };
        TextBox*       get_spouses_name_textBox() { return spouse_name_textbox_; };
        ButtonElement* get_submit_button() { return submit_button_; };

    private:
        TextBox*       name_textbox_;
        TextBox*       spouse_name_textbox_;
        CheckBox*      is_married_checkbox_;
        ButtonElement* submit_button_;
    };

} // namespace

int main(int argc, const char* argv[])
{
    user_interface* ui           = new user_interface();

    InterfaceElement* elements[] = {
        ui->get_name_textbox(),
        ui->get_spouses_name_textBox(),
        ui->get_is_married_checkbox(),
        ui->get_submit_button()
    };

    for (const auto& e : elements)
    {
        std::cout << e->getDescription() << "\n";
    }
    std::cout << "\n";

    ui->get_is_married_checkbox()->setIsChecked(true);

    for (const auto& e : elements)
    {
        std::cout << e->getDescription() << "\n";
    }

    std::cout << "\n";

    ui->get_name_textbox()->changeText("Toot is ready");

    for (const auto& e : elements)
    {
        std::cout << e->getDescription() << "\n";
    }

    delete ui;

    return 0;
}