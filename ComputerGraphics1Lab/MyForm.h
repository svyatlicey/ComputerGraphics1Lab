#pragma once

namespace ComputerGraphics1Lab {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;


	/// <summary>
	/// Сводка для MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	private:
		array<float, 2>^ S;
		array<float, 2>^ proection;
		int cenX, cenY;
		bool isSpiralActive;
		float spiralAngle, spiralRadius, spiralHeight, spiralSpeed;
	private: System::Windows::Forms::Button^ buttonSpiral;
	private: System::Windows::Forms::Timer^ timerSpiral;
		   Graphics^ graphics;

	private:
		void setDefaultPosition() {
			S = gcnew array<float, 2>(12, 4) {
				{ 0, 0, 0, 1 },		// левый нижний угол - А
				{ 0, 60, 0, 1 },	// левый верхний угол - В
				{ 40, 60, 0, 1 },	// правый верхний угол - С
				{ 40, 0, 0, 1 },	// правый нижний угол - D

					//трехмерные точки
				{ 0, 0, 10, 1 },	// левый нижний угол - А'
				{ 0, 60, 10, 1 },	// левый верхний угол - В'
				{ 40, 60, 10, 1 },	// правый верхний угол - С'
				{ 40, 0, 10, 1 }	// правый нижний угол - D'
			};
		}
	private:
		array<float, 2>^ Mult(array<float, 2>^ X, array<float, 2>^ Y) {
			int rowX = X->GetLength(0);
			int colX = X->GetLength(1);
			int rowY = Y->GetLength(0);
			int colY = Y->GetLength(1);

			if (colX != rowY)
				throw gcnew ArgumentException("Matrix dimensions don't match for multiplication");

			array<float, 2>^ result = gcnew array<float, 2>(rowX, colY);

			for (int i = 0; i < rowX; i++) {
				for (int j = 0; j < colY; j++) {
					for (int k = 0; k < rowY; k++) {
						result[i, j] += X[i, k] * Y[k, j];
					}
				}
			}

			return result;
		}
	private:
		void drawAxis() {
			graphics = this->CreateGraphics();
			graphics->Clear(Color::White);

			array<float, 2>^ Axis = gcnew array<float, 2>(10, 4) {
				{ 0, 0, 0, 1 },        // 0: начало координат
				{ 500, 0, 0, 1 },      // 1: конец оси X
				{ 0, 400, 0, 1 },      // 2: конец оси Y  
				{ 0, 0, 500, 1 },      // 3: конец оси Z
				{ 490, 5, 0, 1 },      // 4: стрелка X (правая)
				{ 490, -5, 0, 1 },     // 5: стрелка X (левая)
				{ 5, 390, 0, 1 },      // 6: стрелка Y (верхняя)
				{ -5, 390, 0, 1 },     // 7: стрелка Y (нижняя)
				{ 12, 0, 495, 1 },     // 8: стрелка Z (верхняя)
				{ -10, 0, 480, 1 }     // 9: стрелка Z (нижняя)
			};

			Axis = Mult(Axis, proection);

			Pen^ grayPen = gcnew Pen(Color::Gray);

			// Ось X
			graphics->DrawLine(grayPen, Axis[0, 0], Axis[0, 1], Axis[1, 0], Axis[1, 1]);
			graphics->DrawLine(grayPen, Axis[1, 0], Axis[1, 1], Axis[4, 0], Axis[4, 1]);
			graphics->DrawLine(grayPen, Axis[1, 0], Axis[1, 1], Axis[5, 0], Axis[5, 1]);

			// Ось Y
			graphics->DrawLine(grayPen, Axis[0, 0], Axis[0, 1], Axis[2, 0], Axis[2, 1]);
			graphics->DrawLine(grayPen, Axis[2, 0], Axis[2, 1], Axis[6, 0], Axis[6, 1]);
			graphics->DrawLine(grayPen, Axis[2, 0], Axis[2, 1], Axis[7, 0], Axis[7, 1]);

			// Ось Z
			graphics->DrawLine(grayPen, Axis[0, 0], Axis[0, 1], Axis[3, 0], Axis[3, 1]);
			graphics->DrawLine(grayPen, Axis[3, 0], Axis[3, 1], Axis[8, 0], Axis[8, 1]);
			graphics->DrawLine(grayPen, Axis[3, 0], Axis[3, 1], Axis[9, 0], Axis[9, 1]);

		}
	private:
	private: void drawS() {
		graphics = this->CreateGraphics();
		graphics->Clear(Color::White);

		drawAxis(); // Сначала рисуем оси координат

		// Применяем проекцию к точкам буквы
		array<float, 2>^ matrixDraw = Mult(S, proection);

		Pen^ bluePen = gcnew Pen(Color::Blue, 2); // Синий цвет для буквы C

		// Рисуем переднюю грань буквы C (без правой вертикальной линии)
		// Левая вертикальная линия
		graphics->DrawLine(bluePen, matrixDraw[0, 0], matrixDraw[0, 1], matrixDraw[1, 0], matrixDraw[1, 1]);
		// Верхняя горизонтальная линия
		graphics->DrawLine(bluePen, matrixDraw[1, 0], matrixDraw[1, 1], matrixDraw[2, 0], matrixDraw[2, 1]);
		// Нижняя горизонтальная линия  
		graphics->DrawLine(bluePen, matrixDraw[3, 0], matrixDraw[3, 1], matrixDraw[0, 0], matrixDraw[0, 1]);

		// Рисуем заднюю грань буквы C
		graphics->DrawLine(bluePen, matrixDraw[4, 0], matrixDraw[4, 1], matrixDraw[5, 0], matrixDraw[5, 1]);
		graphics->DrawLine(bluePen, matrixDraw[5, 0], matrixDraw[5, 1], matrixDraw[6, 0], matrixDraw[6, 1]);
		graphics->DrawLine(bluePen, matrixDraw[7, 0], matrixDraw[7, 1], matrixDraw[4, 0], matrixDraw[4, 1]);

		// Соединяем переднюю и заднюю грани (боковые ребра)
		graphics->DrawLine(bluePen, matrixDraw[0, 0], matrixDraw[0, 1], matrixDraw[4, 0], matrixDraw[4, 1]); // нижнее левое
		graphics->DrawLine(bluePen, matrixDraw[1, 0], matrixDraw[1, 1], matrixDraw[5, 0], matrixDraw[5, 1]); // верхнее левое
		graphics->DrawLine(bluePen, matrixDraw[2, 0], matrixDraw[2, 1], matrixDraw[6, 0], matrixDraw[6, 1]); // верхнее правое
		graphics->DrawLine(bluePen, matrixDraw[3, 0], matrixDraw[3, 1], matrixDraw[7, 0], matrixDraw[7, 1]); // нижнее правое
	}


	public:
		MyForm(void)
		{
			InitializeComponent();
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			cenX = this->ClientSize.Width / 2 + 250;
			cenY = this->ClientSize.Height / 2 + 250;
			setDefaultPosition();

			float cosValue = (float)(Math::Cos(Math::PI / 4));
			proection = gcnew array<float, 2>(4, 4) {
				{ 1, 0, 0, 0 },
				{ 0,-1,0,0 },
				{ -cosValue / 2, cosValue / 2,0,0 },
				{ cenX,cenY,0,1 }
			};
			
			// Инициализация переменных спирали
			isSpiralActive = false;
			spiralAngle = 0.0f;
			spiralRadius = 0.0f;
			spiralHeight = 0.0f;
			spiralSpeed = 0.0f;
			
			drawS();


		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ buttonDefaultPosition;
	private: System::Windows::Forms::Label^ labelTravel;
	private: System::Windows::Forms::TextBox^ textBoxTravel;
	private: System::Windows::Forms::Button^ buttonTravelPlusX;
	private: System::Windows::Forms::Button^ buttonTravelPlusZ;





	private: System::Windows::Forms::Button^ buttonTravelPlusY;
	private: System::Windows::Forms::Button^ buttonTravelMinusY;
	private: System::Windows::Forms::Button^ buttonTravelMinusZ;



	private: System::Windows::Forms::Button^ buttonTravelMinusX;
	private: System::Windows::Forms::TextBox^ textBoxRotation;

	private: System::Windows::Forms::Label^ labelRotation;
	private: System::Windows::Forms::Button^ buttonRotateLeftY;
	private: System::Windows::Forms::Button^ buttonRotateLeftZ;


	private: System::Windows::Forms::Button^ buttonRotateLeftX;

	private: System::Windows::Forms::Button^ buttonRotateRightY;
	private: System::Windows::Forms::Button^ buttonRotateRightZ;


	private: System::Windows::Forms::Button^ buttonRotateRightX;
	private: System::Windows::Forms::Button^ buttonMirorXY;
	private: System::Windows::Forms::Button^ buttonMirorXZ;
	private: System::Windows::Forms::Button^ buttonMirorYZ;
	private: System::Windows::Forms::Button^ buttonStretch;
	private: System::Windows::Forms::Button^ buttonComprasion;
private: System::ComponentModel::IContainer^ components;



	protected:

	protected:

	private:
		/// <summary>
		/// Обязательная переменная конструктора.
		/// </summary>


#pragma region Windows Form Designer generated code
		/// <summary>
		/// Требуемый метод для поддержки конструктора — не изменяйте 
		/// содержимое этого метода с помощью редактора кода.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->buttonDefaultPosition = (gcnew System::Windows::Forms::Button());
			this->labelTravel = (gcnew System::Windows::Forms::Label());
			this->textBoxTravel = (gcnew System::Windows::Forms::TextBox());
			this->buttonTravelPlusX = (gcnew System::Windows::Forms::Button());
			this->buttonTravelPlusZ = (gcnew System::Windows::Forms::Button());
			this->buttonTravelPlusY = (gcnew System::Windows::Forms::Button());
			this->buttonTravelMinusY = (gcnew System::Windows::Forms::Button());
			this->buttonTravelMinusZ = (gcnew System::Windows::Forms::Button());
			this->buttonTravelMinusX = (gcnew System::Windows::Forms::Button());
			this->textBoxRotation = (gcnew System::Windows::Forms::TextBox());
			this->labelRotation = (gcnew System::Windows::Forms::Label());
			this->buttonRotateLeftY = (gcnew System::Windows::Forms::Button());
			this->buttonRotateLeftZ = (gcnew System::Windows::Forms::Button());
			this->buttonRotateLeftX = (gcnew System::Windows::Forms::Button());
			this->buttonRotateRightY = (gcnew System::Windows::Forms::Button());
			this->buttonRotateRightZ = (gcnew System::Windows::Forms::Button());
			this->buttonRotateRightX = (gcnew System::Windows::Forms::Button());
			this->buttonMirorXY = (gcnew System::Windows::Forms::Button());
			this->buttonMirorXZ = (gcnew System::Windows::Forms::Button());
			this->buttonMirorYZ = (gcnew System::Windows::Forms::Button());
			this->buttonStretch = (gcnew System::Windows::Forms::Button());
			this->buttonComprasion = (gcnew System::Windows::Forms::Button());
			this->buttonSpiral = (gcnew System::Windows::Forms::Button());
			this->timerSpiral = (gcnew System::Windows::Forms::Timer(this->components));
			this->SuspendLayout();
			// 
			// buttonDefaultPosition
			// 
			this->buttonDefaultPosition->Location = System::Drawing::Point(23, 12);
			this->buttonDefaultPosition->Name = L"buttonDefaultPosition";
			this->buttonDefaultPosition->Size = System::Drawing::Size(153, 23);
			this->buttonDefaultPosition->TabIndex = 0;
			this->buttonDefaultPosition->Text = L"Начальная позиция";
			this->buttonDefaultPosition->UseVisualStyleBackColor = true;
			this->buttonDefaultPosition->Click += gcnew System::EventHandler(this, &MyForm::buttonDefaultPosition_Click);
			// 
			// labelTravel
			// 
			this->labelTravel->AutoSize = true;
			this->labelTravel->Location = System::Drawing::Point(20, 50);
			this->labelTravel->Name = L"labelTravel";
			this->labelTravel->Size = System::Drawing::Size(80, 13);
			this->labelTravel->TabIndex = 1;
			this->labelTravel->Text = L"Перемещение";
			// 
			// textBoxTravel
			// 
			this->textBoxTravel->Location = System::Drawing::Point(106, 50);
			this->textBoxTravel->Name = L"textBoxTravel";
			this->textBoxTravel->Size = System::Drawing::Size(70, 20);
			this->textBoxTravel->TabIndex = 2;
			// 
			// buttonTravelPlusX
			// 
			this->buttonTravelPlusX->Location = System::Drawing::Point(23, 76);
			this->buttonTravelPlusX->Name = L"buttonTravelPlusX";
			this->buttonTravelPlusX->Size = System::Drawing::Size(44, 27);
			this->buttonTravelPlusX->TabIndex = 3;
			this->buttonTravelPlusX->Text = L"X+";
			this->buttonTravelPlusX->UseVisualStyleBackColor = true;
			this->buttonTravelPlusX->Click += gcnew System::EventHandler(this, &MyForm::buttonTravelPlusX_Click);
			// 
			// buttonTravelPlusZ
			// 
			this->buttonTravelPlusZ->Location = System::Drawing::Point(132, 76);
			this->buttonTravelPlusZ->Name = L"buttonTravelPlusZ";
			this->buttonTravelPlusZ->Size = System::Drawing::Size(44, 27);
			this->buttonTravelPlusZ->TabIndex = 7;
			this->buttonTravelPlusZ->Text = L"Z+";
			this->buttonTravelPlusZ->UseVisualStyleBackColor = true;
			this->buttonTravelPlusZ->Click += gcnew System::EventHandler(this, &MyForm::buttonTravelPlusZ_Click);
			// 
			// buttonTravelPlusY
			// 
			this->buttonTravelPlusY->Location = System::Drawing::Point(78, 76);
			this->buttonTravelPlusY->Name = L"buttonTravelPlusY";
			this->buttonTravelPlusY->Size = System::Drawing::Size(44, 27);
			this->buttonTravelPlusY->TabIndex = 8;
			this->buttonTravelPlusY->Text = L"Y+";
			this->buttonTravelPlusY->UseVisualStyleBackColor = true;
			this->buttonTravelPlusY->Click += gcnew System::EventHandler(this, &MyForm::buttonTravelPlusY_Click);
			// 
			// buttonTravelMinusY
			// 
			this->buttonTravelMinusY->Location = System::Drawing::Point(78, 109);
			this->buttonTravelMinusY->Name = L"buttonTravelMinusY";
			this->buttonTravelMinusY->Size = System::Drawing::Size(44, 27);
			this->buttonTravelMinusY->TabIndex = 11;
			this->buttonTravelMinusY->Text = L"Y-";
			this->buttonTravelMinusY->UseVisualStyleBackColor = true;
			this->buttonTravelMinusY->Click += gcnew System::EventHandler(this, &MyForm::buttonTravelMinusY_Click);
			// 
			// buttonTravelMinusZ
			// 
			this->buttonTravelMinusZ->Location = System::Drawing::Point(132, 109);
			this->buttonTravelMinusZ->Name = L"buttonTravelMinusZ";
			this->buttonTravelMinusZ->Size = System::Drawing::Size(44, 27);
			this->buttonTravelMinusZ->TabIndex = 10;
			this->buttonTravelMinusZ->Text = L"Z-";
			this->buttonTravelMinusZ->UseVisualStyleBackColor = true;
			this->buttonTravelMinusZ->Click += gcnew System::EventHandler(this, &MyForm::buttonTravelMinusZ_Click);
			// 
			// buttonTravelMinusX
			// 
			this->buttonTravelMinusX->Location = System::Drawing::Point(23, 109);
			this->buttonTravelMinusX->Name = L"buttonTravelMinusX";
			this->buttonTravelMinusX->Size = System::Drawing::Size(44, 27);
			this->buttonTravelMinusX->TabIndex = 9;
			this->buttonTravelMinusX->Text = L"X-";
			this->buttonTravelMinusX->UseVisualStyleBackColor = true;
			this->buttonTravelMinusX->Click += gcnew System::EventHandler(this, &MyForm::buttonTravelMinusX_Click);
			// 
			// textBoxRotation
			// 
			this->textBoxRotation->Location = System::Drawing::Point(106, 144);
			this->textBoxRotation->Name = L"textBoxRotation";
			this->textBoxRotation->Size = System::Drawing::Size(70, 20);
			this->textBoxRotation->TabIndex = 13;
			// 
			// labelRotation
			// 
			this->labelRotation->AutoSize = true;
			this->labelRotation->Location = System::Drawing::Point(20, 147);
			this->labelRotation->Name = L"labelRotation";
			this->labelRotation->Size = System::Drawing::Size(59, 13);
			this->labelRotation->TabIndex = 12;
			this->labelRotation->Text = L"Вращение";
			// 
			// buttonRotateLeftY
			// 
			this->buttonRotateLeftY->Location = System::Drawing::Point(78, 207);
			this->buttonRotateLeftY->Name = L"buttonRotateLeftY";
			this->buttonRotateLeftY->Size = System::Drawing::Size(44, 27);
			this->buttonRotateLeftY->TabIndex = 19;
			this->buttonRotateLeftY->Text = L"Y - L";
			this->buttonRotateLeftY->UseVisualStyleBackColor = true;
			this->buttonRotateLeftY->Click += gcnew System::EventHandler(this, &MyForm::buttonRotateLeftY_Click);
			// 
			// buttonRotateLeftZ
			// 
			this->buttonRotateLeftZ->Location = System::Drawing::Point(132, 207);
			this->buttonRotateLeftZ->Name = L"buttonRotateLeftZ";
			this->buttonRotateLeftZ->Size = System::Drawing::Size(44, 27);
			this->buttonRotateLeftZ->TabIndex = 18;
			this->buttonRotateLeftZ->Text = L"Z - L";
			this->buttonRotateLeftZ->UseVisualStyleBackColor = true;
			this->buttonRotateLeftZ->Click += gcnew System::EventHandler(this, &MyForm::buttonRotateLeftZ_Click);
			// 
			// buttonRotateLeftX
			// 
			this->buttonRotateLeftX->Location = System::Drawing::Point(23, 207);
			this->buttonRotateLeftX->Name = L"buttonRotateLeftX";
			this->buttonRotateLeftX->Size = System::Drawing::Size(44, 27);
			this->buttonRotateLeftX->TabIndex = 17;
			this->buttonRotateLeftX->Text = L"X - L";
			this->buttonRotateLeftX->UseVisualStyleBackColor = true;
			this->buttonRotateLeftX->Click += gcnew System::EventHandler(this, &MyForm::buttonRotateLeftX_Click);
			// 
			// buttonRotateRightY
			// 
			this->buttonRotateRightY->Location = System::Drawing::Point(78, 174);
			this->buttonRotateRightY->Name = L"buttonRotateRightY";
			this->buttonRotateRightY->Size = System::Drawing::Size(44, 27);
			this->buttonRotateRightY->TabIndex = 16;
			this->buttonRotateRightY->Text = L"Y - R";
			this->buttonRotateRightY->UseVisualStyleBackColor = true;
			this->buttonRotateRightY->Click += gcnew System::EventHandler(this, &MyForm::buttonRotateRightY_Click);
			// 
			// buttonRotateRightZ
			// 
			this->buttonRotateRightZ->Location = System::Drawing::Point(132, 174);
			this->buttonRotateRightZ->Name = L"buttonRotateRightZ";
			this->buttonRotateRightZ->Size = System::Drawing::Size(44, 27);
			this->buttonRotateRightZ->TabIndex = 15;
			this->buttonRotateRightZ->Text = L"Z - R";
			this->buttonRotateRightZ->UseVisualStyleBackColor = true;
			this->buttonRotateRightZ->Click += gcnew System::EventHandler(this, &MyForm::buttonRotateRightZ_Click);
			// 
			// buttonRotateRightX
			// 
			this->buttonRotateRightX->Location = System::Drawing::Point(23, 174);
			this->buttonRotateRightX->Name = L"buttonRotateRightX";
			this->buttonRotateRightX->Size = System::Drawing::Size(44, 27);
			this->buttonRotateRightX->TabIndex = 14;
			this->buttonRotateRightX->Text = L"X - R";
			this->buttonRotateRightX->UseVisualStyleBackColor = true;
			this->buttonRotateRightX->Click += gcnew System::EventHandler(this, &MyForm::buttonRotateRightX_Click);
			// 
			// buttonMirorXY
			// 
			this->buttonMirorXY->Location = System::Drawing::Point(23, 240);
			this->buttonMirorXY->Name = L"buttonMirorXY";
			this->buttonMirorXY->Size = System::Drawing::Size(153, 23);
			this->buttonMirorXY->TabIndex = 20;
			this->buttonMirorXY->Text = L"Отражение OXY";
			this->buttonMirorXY->UseVisualStyleBackColor = true;
			this->buttonMirorXY->Click += gcnew System::EventHandler(this, &MyForm::buttonMirorXY_Click);
			// 
			// buttonMirorXZ
			// 
			this->buttonMirorXZ->Location = System::Drawing::Point(23, 269);
			this->buttonMirorXZ->Name = L"buttonMirorXZ";
			this->buttonMirorXZ->Size = System::Drawing::Size(153, 23);
			this->buttonMirorXZ->TabIndex = 21;
			this->buttonMirorXZ->Text = L"Отражение OXZ";
			this->buttonMirorXZ->UseVisualStyleBackColor = true;
			this->buttonMirorXZ->Click += gcnew System::EventHandler(this, &MyForm::buttonMirorXZ_Click);
			// 
			// buttonMirorYZ
			// 
			this->buttonMirorYZ->Location = System::Drawing::Point(23, 298);
			this->buttonMirorYZ->Name = L"buttonMirorYZ";
			this->buttonMirorYZ->Size = System::Drawing::Size(153, 23);
			this->buttonMirorYZ->TabIndex = 22;
			this->buttonMirorYZ->Text = L"Отражение OYZ";
			this->buttonMirorYZ->UseVisualStyleBackColor = true;
			this->buttonMirorYZ->Click += gcnew System::EventHandler(this, &MyForm::buttonMirorYZ_Click);
			// 
			// buttonStretch
			// 
			this->buttonStretch->Location = System::Drawing::Point(23, 327);
			this->buttonStretch->Name = L"buttonStretch";
			this->buttonStretch->Size = System::Drawing::Size(153, 23);
			this->buttonStretch->TabIndex = 23;
			this->buttonStretch->Text = L"Растяжение";
			this->buttonStretch->UseVisualStyleBackColor = true;
			this->buttonStretch->Click += gcnew System::EventHandler(this, &MyForm::buttonStretch_Click);
			// 
			// buttonComprasion
			// 
			this->buttonComprasion->Location = System::Drawing::Point(23, 356);
			this->buttonComprasion->Name = L"buttonComprasion";
			this->buttonComprasion->Size = System::Drawing::Size(153, 23);
			this->buttonComprasion->TabIndex = 24;
			this->buttonComprasion->Text = L"Сжатие";
			this->buttonComprasion->UseVisualStyleBackColor = true;
			this->buttonComprasion->Click += gcnew System::EventHandler(this, &MyForm::buttonComprasion_Click);
			// 
			// buttonSpiral
			// 
			this->buttonSpiral->Location = System::Drawing::Point(23, 385);
			this->buttonSpiral->Name = L"buttonSpiral";
			this->buttonSpiral->Size = System::Drawing::Size(153, 23);
			this->buttonSpiral->TabIndex = 25;
			this->buttonSpiral->Text = L"Вращение по спирали";
			this->buttonSpiral->UseVisualStyleBackColor = true;
			this->buttonSpiral->Click += gcnew System::EventHandler(this, &MyForm::buttonSpiral_Click);
			// 
			// timerSpiral
			// 
			this->timerSpiral->Interval = 50;
			this->timerSpiral->Tick += gcnew System::EventHandler(this, &MyForm::timerSpiral_Tick);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(711, 511);
			this->Controls->Add(this->buttonSpiral);
			this->Controls->Add(this->buttonComprasion);
			this->Controls->Add(this->buttonStretch);
			this->Controls->Add(this->buttonMirorYZ);
			this->Controls->Add(this->buttonMirorXZ);
			this->Controls->Add(this->buttonMirorXY);
			this->Controls->Add(this->buttonRotateLeftY);
			this->Controls->Add(this->buttonRotateLeftZ);
			this->Controls->Add(this->buttonRotateLeftX);
			this->Controls->Add(this->buttonRotateRightY);
			this->Controls->Add(this->buttonRotateRightZ);
			this->Controls->Add(this->buttonRotateRightX);
			this->Controls->Add(this->textBoxRotation);
			this->Controls->Add(this->labelRotation);
			this->Controls->Add(this->buttonTravelMinusY);
			this->Controls->Add(this->buttonTravelMinusZ);
			this->Controls->Add(this->buttonTravelMinusX);
			this->Controls->Add(this->buttonTravelPlusY);
			this->Controls->Add(this->buttonTravelPlusZ);
			this->Controls->Add(this->buttonTravelPlusX);
			this->Controls->Add(this->textBoxTravel);
			this->Controls->Add(this->labelTravel);
			this->Controls->Add(this->buttonDefaultPosition);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private: System::Void buttonDefaultPosition_Click(System::Object^ sender, System::EventArgs^ e) {
		setDefaultPosition();
		drawS();
	}

	private: System::Void buttonTravelPlusX_Click(System::Object^ sender, System::EventArgs^ e) {

		int toMove;
		try {
			toMove = Convert::ToInt32(textBoxTravel->Text);
			
		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		array<float, 2>^ Move = gcnew array<float, 2>(4, 4) {
			{ 1, 0, 0, 0 },
			{ 0,1,0,0 },
			{0,0,1,0},
			{ toMove,0,0,1 }
		};
		S = Mult(S, Move);
		
		drawS();

	}
	private: System::Void buttonTravelMinusX_Click(System::Object^ sender, System::EventArgs^ e) {
		int toMove;
		try {
			toMove = Convert::ToInt32(textBoxTravel->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		array<float, 2>^ Move = gcnew array<float, 2>(4, 4) {
			{ 1, 0, 0, 0 },
			{ 0,1,0,0 },
			{ 0,0,1,0 },
			{ -toMove,0,0,1 }
		};
		S = Mult(S, Move);

		drawS();
	}
	private: System::Void buttonTravelPlusY_Click(System::Object^ sender, System::EventArgs^ e) {
		int toMove;
		try {
			toMove = Convert::ToInt32(textBoxTravel->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		array<float, 2>^ Move = gcnew array<float, 2>(4, 4) {
			{ 1, 0, 0, 0 },
			{ 0,1,0,0 },
			{ 0,0,1,0 },
			{ 0,toMove,0,1 }
		};
		S = Mult(S, Move);

		drawS();
	}
	private: System::Void buttonTravelMinusY_Click(System::Object^ sender, System::EventArgs^ e) {
		int toMove;
		try {
			toMove = Convert::ToInt32(textBoxTravel->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		array<float, 2>^ Move = gcnew array<float, 2>(4, 4) {
			{ 1, 0, 0, 0 },
			{ 0,1,0,0 },
			{ 0,0,1,0 },
			{ 0,-toMove,0,1 }
		};
		S = Mult(S, Move);

		drawS();
	}
	private: System::Void buttonTravelPlusZ_Click(System::Object^ sender, System::EventArgs^ e) {
		int toMove;
		try {
			toMove = Convert::ToInt32(textBoxTravel->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		array<float, 2>^ Move = gcnew array<float, 2>(4, 4) {
			{ 1, 0, 0, 0 },
			{ 0,1,0,0 },
			{ 0,0,1,0 },
			{ 0,0,toMove,1 }
		};
		S = Mult(S, Move);

		drawS();
	}
	private: System::Void buttonTravelMinusZ_Click(System::Object^ sender, System::EventArgs^ e) {
		int toMove;
		try {
			toMove = Convert::ToInt32(textBoxTravel->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		array<float, 2>^ Move = gcnew array<float, 2>(4, 4) {
			{ 1, 0, 0, 0 },
			{ 0,1,0,0 },
			{ 0,0,1,0 },
			{ 0,0,-toMove,1 }
		};
		S = Mult(S, Move);

		drawS();
	}
	private: System::Void buttonMirorXY_Click(System::Object^ sender, System::EventArgs^ e) {
		array<float, 2>^ Mirror = gcnew array<float, 2>(4, 4) {
			{ 1, 0, 0, 0 },
			{ 0,1,0,0 },
			{ 0,0,-1,0 },
			{ 0,0,0,1 }
		};
		S = Mult(S, Mirror);
		drawS();
	}
	private: System::Void buttonMirorXZ_Click(System::Object^ sender, System::EventArgs^ e) {
		array<float, 2>^ Mirror = gcnew array<float, 2>(4, 4) {
			{ 1, 0, 0, 0 },
			{ 0,-1,0,0 },
			{ 0,0,1,0 },
			{ 0,0,0,1 }
		};
		S = Mult(S, Mirror);
		drawS();
	}
	private: System::Void buttonMirorYZ_Click(System::Object^ sender, System::EventArgs^ e) {
		array<float, 2>^ Mirror = gcnew array<float, 2>(4, 4) {
			{ -1, 0, 0, 0 },
			{ 0,1,0,0 },
			{ 0,0,1,0 },
			{ 0,0,0,1 }
		};
		S = Mult(S, Mirror);
		drawS();
	}
	private: System::Void buttonRotateRightX_Click(System::Object^ sender, System::EventArgs^ e) {
		int toRotate;
		try {
			toRotate = Convert::ToInt32(textBoxRotation->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		//Перевод в радианы
		float angle = (float)(toRotate * Math::PI / 180);
		array<float, 2>^ Rotate = gcnew array<float, 2>(4, 4) {
			{ 1, 0, 0, 0 },
			{ 0,(float)Math::Cos(angle),-((float)Math::Sin(angle)),0 },
			{ 0,(float)Math::Sin(angle),(float)Math::Cos(angle),0 },
			{ 0,0,0,1 }
		};
		S = Mult(S, Rotate);
		drawS();

	}

	private: System::Void buttonRotateLeftX_Click(System::Object^ sender, System::EventArgs^ e) {
		int toRotate;
		try {
			toRotate = Convert::ToInt32(textBoxRotation->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		//Перевод в радианы
		float angle = (float)(toRotate * Math::PI / 180);
		array<float, 2>^ Rotate = gcnew array<float, 2>(4, 4) {
			{ 1, 0, 0, 0 },
			{ 0,(float)Math::Cos(angle),((float)Math::Sin(angle)),0 },
			{ 0,-(float)Math::Sin(angle),(float)Math::Cos(angle),0 },
			{ 0,0,0,1 }
		};
		S = Mult(S, Rotate);
		drawS();
	}
	private: System::Void buttonRotateRightY_Click(System::Object^ sender, System::EventArgs^ e) {
		int toRotate;
		try {
			toRotate = Convert::ToInt32(textBoxRotation->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		//Перевод в радианы
		float angle = (float)(toRotate * Math::PI / 180);
		array<float, 2>^ Rotate = gcnew array<float, 2>(4, 4) {
			{(float)Math::Cos(angle),0,(float)Math::Sin(angle),0 },
			{0,1,0,0},
			{-(float)Math::Sin(angle),0,(float)Math::Cos(angle),0},
			{0,0,0,1}
		};
		S = Mult(S, Rotate);
		drawS();
	}
	private: System::Void buttonRotateLeftY_Click(System::Object^ sender, System::EventArgs^ e) {
		int toRotate;
		try {
			toRotate = Convert::ToInt32(textBoxRotation->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		//Перевод в радианы
		float angle = (float)(toRotate * Math::PI / 180);
		array<float, 2>^ Rotate = gcnew array<float, 2>(4, 4) {
			{ (float)Math::Cos(angle), 0, -(float)Math::Sin(angle), 0 },
			{ 0,1,0,0 },
			{ (float)Math::Sin(angle),0,(float)Math::Cos(angle),0 },
			{ 0,0,0,1 }
		};
		S = Mult(S, Rotate);
		drawS();
	}
	private: System::Void buttonRotateRightZ_Click(System::Object^ sender, System::EventArgs^ e) {
		int toRotate;
		try {
			toRotate = Convert::ToInt32(textBoxRotation->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		//Перевод в радианы
		float angle = (float)(toRotate * Math::PI / 180);
		array<float, 2>^ Rotate = gcnew array<float, 2>(4, 4) {
			{ (float)Math::Cos(angle),-(float)Math::Sin(angle), 0, 0 },
			{ (float)Math::Sin(angle),(float)Math::Cos(angle), 0, 0 },
			{ 0,0,1,0 },
			{ 0,0,0,1 }
		};
		S = Mult(S, Rotate);
		drawS();
	}
	private: System::Void buttonRotateLeftZ_Click(System::Object^ sender, System::EventArgs^ e) {
		int toRotate;
		try {
			toRotate = Convert::ToInt32(textBoxRotation->Text);

		}
		catch (FormatException^) {
			MessageBox::Show("Введите корректное целое число!", "Ошибка формата");
			return;
		}
		catch (OverflowException^) {
			MessageBox::Show("Число слишком большое или слишком маленькое!", "Ошибка переполнения");
			return;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Произошла ошибка: " + ex->Message, "Ошибка");
			return;
		}
		//Перевод в радианы
		float angle = (float)(toRotate * Math::PI / 180);
		array<float, 2>^ Rotate = gcnew array<float, 2>(4, 4) {
			{ (float)Math::Cos(angle), (float)Math::Sin(angle), 0, 0 },
			{ -(float)Math::Sin(angle),(float)Math::Cos(angle), 0, 0 },
			{ 0,0,1,0 },
			{ 0,0,0,1 }
		};
		S = Mult(S, Rotate);
		drawS();
	}
	private: System::Void buttonStretch_Click(System::Object^ sender, System::EventArgs^ e) {
		array<float, 2>^ Stretch = gcnew array<float, 2>(4, 4) {
			{ 2, 0, 0, 0 },
			{ 0,2,0,0 },
			{ 0,0,2,0 },
			{ 0,0,0,1 }
		};
		S = Mult(S, Stretch);
		drawS();
	}

	private: System::Void buttonComprasion_Click(System::Object^ sender, System::EventArgs^ e) {
		array<float, 2>^ Comprasion = gcnew array<float, 2>(4, 4) {
			{ float(0.5), 0, 0, 0 },
			{ 0,float(0.5),0,0 },
			{ 0,0,float(0.5),0},
			{ 0,0,0,1 }
		};
		S = Mult(S, Comprasion);
		drawS();
	}
private: System::Void buttonSpiral_Click(System::Object^ sender, System::EventArgs^ e) {

	if (!isSpiralActive) {
		// Инициализация параметров спирали
		spiralAngle = 0.0f;
		spiralRadius = 100.0f;  // Начальный радиус спирали
		spiralHeight = 0.0f;   // Начальная высота
		spiralSpeed = 7.5f;    // Начальная скорость (градусов за шаг)
		isSpiralActive = true;

		// Сохраняем начальное положение для спирального движения
		setDefaultPosition();
		timerSpiral->Start();
		buttonSpiral->Text = L"Стоп спираль";
	}
	else {
		// Останавливаем анимацию
		timerSpiral->Stop();
		isSpiralActive = false;
		buttonSpiral->Text = L"Спираль по OY";
	}

}
private: System::Void timerSpiral_Tick(System::Object^ sender, System::EventArgs^ e) {
	// Вычисляем текущие параметры с замедлением
	float currentSpeed = spiralSpeed * (1.0f - spiralAngle / 720.0f); // Замедление
	if (currentSpeed < 0.5f) currentSpeed = 0.5f; // Минимальная скорость

	spiralAngle += currentSpeed;
	if (spiralAngle >= 720.0f) { // 2 полных оборота (720 градусов)
		timerSpiral->Stop();
		isSpiralActive = false;
		buttonSpiral->Text = L"Спираль по OY";
		return;
	}

	// Уменьшаем радиус спирали (сходящаяся спираль)
	spiralRadius = 100.0f * (1.0f - spiralAngle / 720.0f);

	// Увеличиваем высоту (движение вдоль оси OY)
	spiralHeight = 100.0f * (spiralAngle / 720.0f);

	// Вычисляем текущее положение на спирали
	float angleRad = (float)(spiralAngle * Math::PI / 180.0);
	float x = spiralRadius * (float)Math::Cos(angleRad);
	float z = spiralRadius * (float)Math::Sin(angleRad);
	float y = spiralHeight;

	// Создаем матрицу преобразования для спирального движения
	array<float, 2>^ spiralTransform = gcnew array<float, 2>(4, 4) {
		{ 1, 0, 0, 0 },
		{ 0, 1, 0, 0 },
		{ 0, 0, 1, 0 },
		{ x, y, z, 1 }
	};

	// Применяем преобразование к исходной фигуре
	setDefaultPosition();
	S = Mult(S, spiralTransform);

	// Добавляем вращение вокруг оси OY для ориентации фигуры
	array<float, 2>^ rotation = gcnew array<float, 2>(4, 4) {
		{ (float)Math::Cos(angleRad), 0, (float)Math::Sin(angleRad), 0 },
		{ 0, 1, 0, 0 },
		{ -(float)Math::Sin(angleRad), 0, (float)Math::Cos(angleRad), 0 },
		{ 0, 0, 0, 1 }
	};

	S = Mult(S, rotation);
	drawS();
}
};
}

