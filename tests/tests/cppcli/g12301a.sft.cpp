//remark:C++/CLI interface implementation rules
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

public interface class I1
{
	void f();
};

public interface class I2
{
	generic<typename T>
	void f();
};

public ref class R : I1, I2
{
public:
	virtual void f() override{} // warning
private:
	generic <typename T>
	virtual void f() override sealed = I2::f{} // warning
};

public value class V : I1, I2
{
internal:
	virtual void f() override{} // warning
protected:
	generic <typename T>
	virtual void f() override = I2::f{} // warning
};

