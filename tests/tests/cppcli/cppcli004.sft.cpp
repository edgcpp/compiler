/* Created on 04/11/11. */
/* GNATS entry EDGcpfe/11615. */
//options_all:--cppcli
//type:fn
public delegate void EventHandler(System::Object^ sender, System::EventArgs^ e);

public ref struct MyButton {
	event EventHandler^ Click {
//		void add(EventHandler^ d){}
//		void remove(EventHandler^ d){}
	}
};

public ref class LoginDialog  {
	MyButton^ OkButton;
	MyButton^ CancelButton;
public:
	LoginDialog() {
		OkButton->Click::add();
		OkButton->Click::remove();
		OkButton->Click::raise();
	}
	void OkButtonClick(Object^ sender, System::EventArgs^ e) {
		// Handle OkButton->Click event
	}
	void CancelButtonClick(Object^ sender, System::EventArgs^ e) {
		// Handle CancelButton->Click event
	}
};
