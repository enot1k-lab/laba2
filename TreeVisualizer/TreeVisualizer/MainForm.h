#pragma once
#include "TreeVisualizer.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

public ref class MainForm : public System::Windows::Forms::Form
{
private:
    BinarySearchTree* tree;
    System::Windows::Forms::TextBox^ textBoxInput;
    System::Windows::Forms::TextBox^ textBoxThreshold;
    System::Windows::Forms::RichTextBox^ textBoxOutput;
    System::Windows::Forms::Button^ buttonBuildTree;
    System::Windows::Forms::Button^ buttonPreorder;
    System::Windows::Forms::Button^ buttonFindMax;
    System::Windows::Forms::Button^ buttonRemoveGreater;
    System::Windows::Forms::Button^ buttonClear;
    System::Windows::Forms::Button^ buttonVisualize;
    System::Windows::Forms::Label^ label1;
    System::Windows::Forms::Label^ label2;
    System::Windows::Forms::Panel^ panelTree;
    System::ComponentModel::Container^ components;

    float scaleFactor;
    int offsetX;
    int offsetY;
    bool isDragging;
    Point lastMousePos;

public:
    MainForm(void)
    {
        InitializeComponent();
        tree = new BinarySearchTree();
        scaleFactor = 1.0f;
        offsetX = 0;
        offsetY = 0;
        isDragging = false;
        lastMousePos = Point(0, 0);
    }

protected:
    ~MainForm()
    {
        if (components)
        {
            delete components;
        }
        delete tree;
    }

private:
    void InitializeComponent(void)
    {
        this->textBoxInput = (gcnew System::Windows::Forms::TextBox());
        this->buttonBuildTree = (gcnew System::Windows::Forms::Button());
        this->textBoxOutput = (gcnew System::Windows::Forms::RichTextBox());
        this->buttonPreorder = (gcnew System::Windows::Forms::Button());
        this->buttonFindMax = (gcnew System::Windows::Forms::Button());
        this->buttonRemoveGreater = (gcnew System::Windows::Forms::Button());
        this->textBoxThreshold = (gcnew System::Windows::Forms::TextBox());
        this->label1 = (gcnew System::Windows::Forms::Label());
        this->label2 = (gcnew System::Windows::Forms::Label());
        this->buttonClear = (gcnew System::Windows::Forms::Button());
        this->buttonVisualize = (gcnew System::Windows::Forms::Button());
        this->panelTree = (gcnew System::Windows::Forms::Panel());
        this->SuspendLayout();

        // textBoxInput
        this->textBoxInput->Location = System::Drawing::Point(12, 30);
        this->textBoxInput->Name = L"textBoxInput";
        this->textBoxInput->Size = System::Drawing::Size(300, 20);
        this->textBoxInput->TabIndex = 0;
        this->textBoxInput->Text = L"5 3 7 2 4 6 8";
        this->textBoxInput->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left | System::Windows::Forms::AnchorStyles::Right));

        // buttonBuildTree
        this->buttonBuildTree->Location = System::Drawing::Point(318, 28);
        this->buttonBuildTree->Name = L"buttonBuildTree";
        this->buttonBuildTree->Size = System::Drawing::Size(120, 23);
        this->buttonBuildTree->TabIndex = 1;
        this->buttonBuildTree->Text = L"Построить дерево";
        this->buttonBuildTree->UseVisualStyleBackColor = true;
        this->buttonBuildTree->Click += gcnew System::EventHandler(this, &MainForm::buttonBuildTree_Click);
        this->buttonBuildTree->Anchor = System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right;

        // textBoxOutput
        this->textBoxOutput->Location = System::Drawing::Point(12, 120);
        this->textBoxOutput->Name = L"textBoxOutput";
        this->textBoxOutput->Size = System::Drawing::Size(560, 150);
        this->textBoxOutput->TabIndex = 2;
        this->textBoxOutput->Text = L"";
        this->textBoxOutput->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left | System::Windows::Forms::AnchorStyles::Right));

        // buttonPreorder
        this->buttonPreorder->Location = System::Drawing::Point(12, 60);
        this->buttonPreorder->Name = L"buttonPreorder";
        this->buttonPreorder->Size = System::Drawing::Size(90, 23);
        this->buttonPreorder->TabIndex = 3;
        this->buttonPreorder->Text = L"Префиксный";
        this->buttonPreorder->UseVisualStyleBackColor = true;
        this->buttonPreorder->Click += gcnew System::EventHandler(this, &MainForm::buttonPreorder_Click);

        // buttonFindMax
        this->buttonFindMax->Location = System::Drawing::Point(108, 60);
        this->buttonFindMax->Name = L"buttonFindMax";
        this->buttonFindMax->Size = System::Drawing::Size(90, 23);
        this->buttonFindMax->TabIndex = 4;
        this->buttonFindMax->Text = L"Максимум";
        this->buttonFindMax->UseVisualStyleBackColor = true;
        this->buttonFindMax->Click += gcnew System::EventHandler(this, &MainForm::buttonFindMax_Click);

        // buttonRemoveGreater
        this->buttonRemoveGreater->Location = System::Drawing::Point(204, 60);
        this->buttonRemoveGreater->Name = L"buttonRemoveGreater";
        this->buttonRemoveGreater->Size = System::Drawing::Size(90, 23);
        this->buttonRemoveGreater->TabIndex = 5;
        this->buttonRemoveGreater->Text = L"Удалить >";
        this->buttonRemoveGreater->UseVisualStyleBackColor = true;
        this->buttonRemoveGreater->Click += gcnew System::EventHandler(this, &MainForm::buttonRemoveGreater_Click);

        // textBoxThreshold
        this->textBoxThreshold->Location = System::Drawing::Point(300, 62);
        this->textBoxThreshold->Name = L"textBoxThreshold";
        this->textBoxThreshold->Size = System::Drawing::Size(60, 20);
        this->textBoxThreshold->TabIndex = 6;
        this->textBoxThreshold->Text = L"5";

        // label1
        this->label1->AutoSize = true;
        this->label1->Location = System::Drawing::Point(12, 14);
        this->label1->Name = L"label1";
        this->label1->Size = System::Drawing::Size(137, 13);
        this->label1->TabIndex = 7;
        this->label1->Text = L"Числа (через пробел):";

        // label2
        this->label2->AutoSize = true;
        this->label2->Location = System::Drawing::Point(297, 46);
        this->label2->Name = L"label2";
        this->label2->Size = System::Drawing::Size(63, 13);
        this->label2->TabIndex = 8;
        this->label2->Text = L"Порог:";

        // buttonClear
        this->buttonClear->Location = System::Drawing::Point(366, 60);
        this->buttonClear->Name = L"buttonClear";
        this->buttonClear->Size = System::Drawing::Size(90, 23);
        this->buttonClear->TabIndex = 9;
        this->buttonClear->Text = L"Очистить";
        this->buttonClear->UseVisualStyleBackColor = true;
        this->buttonClear->Click += gcnew System::EventHandler(this, &MainForm::buttonClear_Click);

        // buttonVisualize
        this->buttonVisualize->Location = System::Drawing::Point(462, 60);
        this->buttonVisualize->Name = L"buttonVisualize";
        this->buttonVisualize->Size = System::Drawing::Size(90, 23);
        this->buttonVisualize->TabIndex = 10;
        this->buttonVisualize->Text = L"Визуализация";
        this->buttonVisualize->UseVisualStyleBackColor = true;
        this->buttonVisualize->Click += gcnew System::EventHandler(this, &MainForm::buttonVisualize_Click);

        // panelTree
        this->panelTree->BackColor = System::Drawing::Color::White;
        this->panelTree->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
        this->panelTree->Location = System::Drawing::Point(12, 280);
        this->panelTree->Name = L"panelTree";
        this->panelTree->Size = System::Drawing::Size(760, 400);
        this->panelTree->TabIndex = 11;
        this->panelTree->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MainForm::panelTree_Paint);
        this->panelTree->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left | System::Windows::Forms::AnchorStyles::Right));
        this->panelTree->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &MainForm::panelTree_MouseDown);
        this->panelTree->MouseMove += gcnew System::Windows::Forms::MouseEventHandler(this, &MainForm::panelTree_MouseMove);
        this->panelTree->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &MainForm::panelTree_MouseUp);
        this->panelTree->MouseWheel += gcnew System::Windows::Forms::MouseEventHandler(this, &MainForm::panelTree_MouseWheel);

        // MainForm
        this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
        this->ClientSize = System::Drawing::Size(784, 711);
        this->Controls->Add(this->panelTree);
        this->Controls->Add(this->buttonVisualize);
        this->Controls->Add(this->buttonClear);
        this->Controls->Add(this->label2);
        this->Controls->Add(this->label1);
        this->Controls->Add(this->textBoxThreshold);
        this->Controls->Add(this->buttonRemoveGreater);
        this->Controls->Add(this->buttonFindMax);
        this->Controls->Add(this->buttonPreorder);
        this->Controls->Add(this->textBoxOutput);
        this->Controls->Add(this->buttonBuildTree);
        this->Controls->Add(this->textBoxInput);
        this->Name = L"MainForm";
        this->Text = L"Визуализатор бинарного дерева";
        this->ResumeLayout(false);
        this->PerformLayout();
    }

private:
    array<int>^ ParseNumbers(String^ input) {
        array<String^>^ tokens = input->Split(' ');
        System::Collections::Generic::List<int>^ numbers = gcnew System::Collections::Generic::List<int>();

        for each (String ^ token in tokens) {
            if (!String::IsNullOrWhiteSpace(token)) {
                int number;
                if (Int32::TryParse(token, number)) {
                    numbers->Add(number);
                }
            }
        }

        return numbers->ToArray();
    }

    String^ PreorderToString(BinaryTreeNode* node) {
        if (node == nullptr) return "";

        String^ result = node->value.ToString();
        String^ left = PreorderToString(node->left);
        String^ right = PreorderToString(node->right);

        if (!String::IsNullOrEmpty(left)) result += " " + left;
        if (!String::IsNullOrEmpty(right)) result += " " + right;

        return result;
    }

    // Функция для рекурсивного рисования дерева
    void DrawTree(BinaryTreeNode* node, Graphics^ g, int x, int y, int xOffset, int yOffset) {
        if (node == nullptr) return;

        // Применяем смещение и масштаб
        float scaledX = (x + offsetX) * scaleFactor;
        float scaledY = (y + offsetY) * scaleFactor;
        float scaledSize = 30 * scaleFactor;

        // Рисуем узел
        RectangleF nodeRect = RectangleF(scaledX - scaledSize / 2, scaledY - scaledSize / 2, scaledSize, scaledSize);
        g->FillEllipse(Brushes::LightBlue, nodeRect);
        g->DrawEllipse(Pens::Blue, nodeRect);

        StringFormat^ format = gcnew StringFormat();
        format->Alignment = StringAlignment::Center;
        format->LineAlignment = StringAlignment::Center;

        g->DrawString(node->value.ToString(),
            gcnew System::Drawing::Font("Arial", Math::Max(8.0f, 9 * scaleFactor)),
            Brushes::Black,
            nodeRect,
            format);

        // Рисуем связи с детьми
        if (node->left != nullptr) {
            int childX = x - xOffset;
            int childY = y + yOffset;

            float scaledChildX = (childX + offsetX) * scaleFactor;
            float scaledChildY = (childY + offsetY) * scaleFactor;

            g->DrawLine(Pens::Black, scaledX, scaledY + scaledSize / 2, scaledChildX, scaledChildY - scaledSize / 2);
            DrawTree(node->left, g, childX, childY, xOffset / 2, yOffset);
        }

        if (node->right != nullptr) {
            int childX = x + xOffset;
            int childY = y + yOffset;

            float scaledChildX = (childX + offsetX) * scaleFactor;
            float scaledChildY = (childY + offsetY) * scaleFactor;

            g->DrawLine(Pens::Black, scaledX, scaledY + scaledSize / 2, scaledChildX, scaledChildY - scaledSize / 2);
            DrawTree(node->right, g, childX, childY, xOffset / 2, yOffset);
        }
    }

private:
    System::Void buttonBuildTree_Click(System::Object^ sender, System::EventArgs^ e) {
        try {
            tree->clear();
            array<int>^ numbers = ParseNumbers(textBoxInput->Text);

            if (numbers->Length == 0) {
                textBoxOutput->Text = "Ошибка: введите корректные числа!";
                return;
            }

            for each (int num in numbers) {
                tree->insert(num);
            }

            textBoxOutput->Text = "Дерево построено успешно!\r\n";
            textBoxOutput->AppendText("Количество вершин: " + tree->size().ToString() + "\r\n");
            textBoxOutput->AppendText("Префиксный порядок: " + PreorderToString(tree->getRoot()));

            // Сбрасываем масштаб и смещение
            scaleFactor = 1.0f;
            offsetX = panelTree->Width / 2;
            offsetY = 50;

            panelTree->Invalidate();
        }
        catch (Exception^ ex) {
            textBoxOutput->Text = "Ошибка: " + ex->Message;
        }
    }

    System::Void buttonPreorder_Click(System::Object^ sender, System::EventArgs^ e) {
        try {
            if (tree->size() == 0) {
                textBoxOutput->Text = "Дерево пустое!";
                return;
            }

            textBoxOutput->Text = "Префиксный порядок обхода:\r\n" + PreorderToString(tree->getRoot());
        }
        catch (Exception^ ex) {
            textBoxOutput->Text = "Ошибка: " + ex->Message;
        }
    }

    System::Void buttonFindMax_Click(System::Object^ sender, System::EventArgs^ e) {
        try {
            if (tree->size() == 0) {
                textBoxOutput->Text = "Дерево пустое!";
                return;
            }

            int maxValue, leafCount;
            tree->findMaxAndLeafCount(maxValue, leafCount);

            textBoxOutput->Text = "Максимальное значение: " + maxValue.ToString() + "\r\n" +
                "Количество листьев с максимальным значением: " + leafCount.ToString();
        }
        catch (Exception^ ex) {
            textBoxOutput->Text = "Ошибка: " + ex->Message;
        }
    }

    System::Void buttonRemoveGreater_Click(System::Object^ sender, System::EventArgs^ e) {
        try {
            if (tree->size() == 0) {
                textBoxOutput->Text = "Дерево пустое!";
                return;
            }

            int threshold;
            if (!Int32::TryParse(textBoxThreshold->Text, threshold)) {
                textBoxOutput->Text = "Ошибка: введите корректное число для порога!";
                return;
            }

            int oldSize = tree->size();
            tree->removeGreaterThan(threshold);
            int newSize = tree->size();

            textBoxOutput->Text = "Удалено вершин: " + (oldSize - newSize).ToString() + "\r\n" +
                "Осталось вершин: " + newSize.ToString() + "\r\n" +
                "Текущее дерево: " + PreorderToString(tree->getRoot());

            panelTree->Invalidate();
        }
        catch (Exception^ ex) {
            textBoxOutput->Text = "Ошибка: " + ex->Message;
        }
    }

    System::Void buttonClear_Click(System::Object^ sender, System::EventArgs^ e) {
        tree->clear();
        textBoxOutput->Text = "Дерево очищено!";
        scaleFactor = 1.0f;
        offsetX = 0;
        offsetY = 0;
        panelTree->Invalidate();
    }

    System::Void buttonVisualize_Click(System::Object^ sender, System::EventArgs^ e) {
        panelTree->Invalidate();
    }

    System::Void panelTree_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->Clear(Color::White);
        g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

        if (tree->size() == 0) {
            StringFormat^ format = gcnew StringFormat();
            format->Alignment = StringAlignment::Center;
            format->LineAlignment = StringAlignment::Center;

            RectangleF textArea = RectangleF(0, 0, (float)panelTree->Width, (float)panelTree->Height);
            g->DrawString("Дерево пустое",
                gcnew System::Drawing::Font("Arial", 12),
                Brushes::Gray,
                textArea,
                format);
            return;
        }

        // Рисуем дерево с центром в середине панели
        DrawTree(tree->getRoot(), g, 0, 0, 120, 80);

        // Добавляем информацию о масштабе
        g->DrawString(String::Format("Масштаб: {0:F1}x | Дерево: {1} вершин", scaleFactor, tree->size()),
            gcnew System::Drawing::Font("Arial", 9),
            Brushes::DarkBlue,
            10.0f, 10.0f);

        // Добавляем подсказки по управлению
        g->DrawString("Управление: Колесо мыши - масштаб | ЛКМ + перемещение - прокрутка",
            gcnew System::Drawing::Font("Arial", 8),
            Brushes::DarkGreen,
            10.0f, (float)panelTree->Height - 30.0f);
    }

    // Начало перетаскивания
    System::Void panelTree_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
        if (e->Button == System::Windows::Forms::MouseButtons::Left) {
            isDragging = true;
            lastMousePos = e->Location;
            this->Cursor = Cursors::SizeAll;
        }
    }

    // Перетаскивание для прокрутки
    System::Void panelTree_MouseMove(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
        if (isDragging) {
            offsetX += (e->X - lastMousePos.X) / scaleFactor;
            offsetY += (e->Y - lastMousePos.Y) / scaleFactor;
            lastMousePos = e->Location;
            panelTree->Invalidate();
        }
    }

    // Завершение перетаскивания
    System::Void panelTree_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
        if (e->Button == System::Windows::Forms::MouseButtons::Left) {
            isDragging = false;
            this->Cursor = Cursors::Default;
        }
    }

    // Масштабирование колесом мыши
    System::Void panelTree_MouseWheel(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
        if (tree->size() == 0) return;

        float oldScale = scaleFactor;

        if (e->Delta > 0) {
            scaleFactor = Math::Min(3.0f, scaleFactor * 1.1f);
        }
        else {
            scaleFactor = Math::Max(0.3f, scaleFactor * 0.9f);
        }

        panelTree->Invalidate();
    }
};