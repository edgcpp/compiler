//remark:C++/CLI and implicit __clrcall conventions
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

/*************************************************************************
*  Copyright (C) Microsoft Corp 2005.  All rights reserved.
*
*  Description:  Verify correct ParamToken info in managed value class.
*
*  Author: Amy Lee 
*
*  Date created: 9/27/2005
************************************************************************/
using namespace System;
using namespace System::IO;
using namespace System::Reflection;
using namespace System::Runtime::InteropServices;

#define CA_ParamArray   0x0001
#define CA_Marshal      0x0002
#define CA_UDT          0x0003

//
// struct for storing param name and position info
// 
public ref struct NamePos
{
    String^ m_name; // name of the method
    int m_position; // position of the parameter

    NamePos(String^ name, int position) : m_name(name), m_position(position)
    {
    }
};

//
// struct for storing custom attribute info
// 
public ref struct ParamVer
{
	ParameterAttributes m_paramAttributes; // custom attribute info in the IL
	int m_customAttributes;  // only check for ParamArray or Marshal
	UnmanagedType m_native;	 // type for marshalling.

	ParamVer(ParameterAttributes paramAttributes, int customAttributes, UnmanagedType native) :
		m_paramAttributes(paramAttributes), m_customAttributes(customAttributes), m_native(native)
	{
	}
};

//
// harness: verify different properities of paramtokens
// 
public ref struct Harness
{
    static array<MethodInfo ^> ^globals;
    array<Type^>^ typeArray;

	// MethodInfo is for managed methods, native methods, and native constructors
	MethodInfo^ methodInfo;				//for the members: ReturnTypeCustomAttributes
	// ConstructorInfo is for managed constructors
	ConstructorInfo ^constructorInfo;	//for the members:
	MethodBase ^methodBase;				//for the members: Name, GetParameters

    // 
    // helper function: help VerifyParameterXXX to find the methods 
    // in the assemblies
    //
	bool FunctionInfo(bool native, String^ classname, String^ methodname)
	{
		methodInfo = nullptr;
		constructorInfo = nullptr;
		methodBase = nullptr;
		// NATIVE types
        if (native) 
        {
            for each (MethodInfo^ mi  in globals)
            {
                if (mi->Name == methodname)
                {
                    methodInfo = mi;
                    break;
                }

            }
            if (methodInfo == nullptr)
            {
                #ifdef DEBUG
                Console::WriteLine("ERROR: native method {0} not found", methodname);
                #endif
				return false;
			}
        }
        // Managed types
		else
        {
            for each (Type ^type in typeArray)
            {
				if (classname == type->FullName)
                {
                    array<MethodInfo^>^ methods = type->GetMethods();
                    for each (MethodInfo ^mi in methods)
                    {
                        if (methodname == mi->Name)
                            {
                                methodInfo = mi;
                                break;
                            }
                    }
                    if (methodInfo == nullptr)
                    {
						array<ConstructorInfo^> ^constructors = type->GetConstructors();
						for each(ConstructorInfo ^ci in constructors)
						{
							if(methodname == ci->Name)
							{
								constructorInfo = ci;
								break;
							}
						}
					}
					if(constructorInfo == nullptr && methodInfo==nullptr)
					{
                        #ifdef DEBUG
						Console::WriteLine("ERROR: method {0} not found", methodname);
                        #endif
	                    return false;
					}                
                }
				// break out of the outer loop if we found the function
				if(constructorInfo != nullptr || methodInfo!=nullptr)
				{
					break;
				}
            }
        }
		if(constructorInfo!=nullptr)
		{
			methodBase = constructorInfo;
		}
		else
		{
			methodBase = methodInfo;
		}
		return true;
	}

    //
    // constructor
    // take the assembly and load all the methods in globals
    // 
    Harness (Assembly^ assem)
    {
        typeArray = assem->GetTypes();
        // for native types you have to do getmodule and set the binding flags
        array<Module^>^ modules = assem->GetModules();
        for each (Module ^m in modules)
            globals = m->GetMethods(BindingFlags::Static | BindingFlags::NonPublic | BindingFlags::Public);
    }
    // 
    // verify the ordering and name of parameters
	// native: is this a native method.
	// hidden: number of hidden parameters in the front
    //
    bool VerifyMethodParamOrder(bool native, int hidden, String^ classname, String^ methodname, ...array<NamePos^>^ expectedInfo)
    {
        bool result = true; 
		if(!FunctionInfo(native, classname, methodname))
		{	
			return false;
		}
        #ifdef DEBUG
        Console::WriteLine("[success] found method {0}", methodBase);
        #endif

        array<ParameterInfo^>^ pi = methodBase->GetParameters();
        
        for (int i=0; i+hidden<expectedInfo->Length; i++)
        {
            if (expectedInfo[i]->m_name == pi[i+hidden]->Name)
            {
                #ifdef DEBUG
                Console::WriteLine("[success] parameter name match, found {0}", pi[i+hidden]->Name);
                #endif
                if (expectedInfo[i]->m_position == (pi[i]->Position+1))
                {
                    #ifdef DEBUG
                    Console::WriteLine("[success] parameter position match, found {0}", pi[i]->Position+1);
                    #endif
                }
                else 
                {
                    #ifdef DEBUG
                    Console::WriteLine("ERROR: given position {0}, found position {1}", 
                                    expectedInfo[i]->m_position, pi[i+hidden]->Position+1);
                    #endif
                    result = false;
                }
            }
            else
            {
                #ifdef DEBUG
                Console::WriteLine("ERROR: given name {0}, found name {1}", 
                                    expectedInfo[i]->m_name, pi[i+hidden]->Name);
                #endif
                result = false;
            }
            
        }
        return result;

    }
    //
    // This method does 2 things: 
    //   
    //   Check number of paramters from reflection is the same as what we think.
    //   Check paramter custom attributes and marshal into type is correct or not.
    // 
    // native: Is this an instance from a native method
    // hiddenFront: Number of hidden parameters before the user-defined ones (i.e. this, UdtReturn)
    // hiddenBack: Number of hidden paramters after the user-defined ones (i.e. $initVBase, vararg)
    //
    // 
    bool VerifyMethodParamCA(bool native, int hiddenFront, int hiddenBack,
                            String^ classname, String^ methodname, ... array<ParamVer^>^attributes)
    {
        bool result = true;
        array<Object^> ^custom;  // parameter CA
        
		if(!FunctionInfo(native, classname, methodname))
		{	
			return false;
		}
        // DEBUG
        #ifdef DEBUG
        Console::WriteLine("[success] found method {0}", methodBase);
        #endif
        
        // verify the user specifiy # of params is the same as
        // what reflection says
        
        array<ParameterInfo^>^ aParameterInfo = methodBase->GetParameters();

        if(aParameterInfo->Length != attributes->Length+hiddenFront+hiddenBack)
        {
            #ifdef DEBUG
            Console::WriteLine("ERROR: {0} different number of param tokens {1} and {2}",
                methodBase, aParameterInfo->Length, attributes->Length);
            #endif
            return false;
        }
        #ifdef DEBUG
        Console::WriteLine("[success] verified correct number of param tokens");
        #endif
        for(int j=0; j+hiddenFront<aParameterInfo->Length-hiddenBack; j++)
        {
            if(j<hiddenFront)
            {
                //we are dealing with an extra parameter?
            }
            else 
            {
                ParamVer ^ pv = attributes[j-hiddenFront];
                if((int)aParameterInfo[j]->Attributes != (int)pv->m_paramAttributes)
                {
                    #ifdef DEBUG
                    Console::WriteLine("ERROR: parameter attribute miscompare");
                    Console::WriteLine("one (0x{0:X})", (int)aParameterInfo[j]->Attributes);
                    Console::WriteLine("two (0x{0:X})", (int)pv->m_paramAttributes);
                    #endif
                    result = false;
                }
                else
                {
                    #ifdef DEBUG
                    Console::WriteLine("[success] verified parameter attribute");
                    #endif
                }
                custom = aParameterInfo[j]->GetCustomAttributes(false);
                int customAttribute = 0;
                for each(Attribute ^a in custom)
                {
                    if(a->GetType() == ParamArrayAttribute::typeid)
                    {
                        customAttribute |= CA_ParamArray;
                    }
                    if(a->GetType() == Runtime::InteropServices::MarshalAsAttribute::typeid)
                    {
                        customAttribute |= CA_Marshal;
                        Runtime::InteropServices::MarshalAsAttribute ^maa;
                        maa = dynamic_cast<Runtime::InteropServices::MarshalAsAttribute ^>(a);
                        // maa->Value is the U1 or U2 or ...
                        if(maa->Value != pv->m_native)
                        {
                            #ifdef DEBUG
                            Console::WriteLine("ERROR: marshal to the wrong type");
                            #endif
                            result = false;
                        }
                        else
                        {
                            #ifdef DEBUG
                            Console::WriteLine("[success] paramter ca verified marshal to {0}", maa->Value);
                            #endif
                        }

                    }
                }
                if(customAttribute != pv->m_customAttributes)
                {
                    #ifdef DEBUG
                    Console::WriteLine("error: custom attribute miscompare");
                    Console::WriteLine("one (0x{0:X})", (int)customAttribute);
                    Console::WriteLine("two (0x{0:X})", (int)pv->m_paramAttributes);
                    #endif
                    result = false;
                }
                else
                {
                    #ifdef DEBUG
                    Console::WriteLine("[success] verified custom attributes in parameters");
                    #endif
                }
            }
        }
        return result;
    }

    //
    // This method does 2 things:
    // check return type custom attributes, since return type get inserted in ParamToken[0]
    // check UdtReturns, if udtReturn is true 
    //
    bool VerifyMethodReturnCA (bool native, bool udtReturn, String^ classname, String^ methodname, ParamVer^ retAttr)
    {
        bool result = true;
        array<Object^> ^returnTypeCA;

        if (!FunctionInfo(native, classname, methodname))
        {
            return false;
        }
        #ifdef DEBUG
        Console::WriteLine("[success] found method {0}", methodBase);
        #endif
        
    	returnTypeCA = methodInfo->ReturnTypeCustomAttributes->GetCustomAttributes(false);
        int customAttribute = 0;
        for each (Attribute ^a in returnTypeCA)
        {
            if(a->GetType() == ParamArrayAttribute::typeid)
            {
                customAttribute |= CA_ParamArray;
            }
            if(a->GetType() == Runtime::InteropServices::MarshalAsAttribute::typeid)
            {
                customAttribute |= CA_Marshal;
                Runtime::InteropServices::MarshalAsAttribute ^maa;
                maa = dynamic_cast<Runtime::InteropServices::MarshalAsAttribute ^>(a);
                // maa->Value is the U1 or U2 or ...
                if(maa->Value != retAttr->m_native)
                {
                    #ifdef DEBUG
                    Console::WriteLine("error: return type marshal to the wrong size");
                    #endif
                    result = false;
                }
                else
                {
                    #ifdef DEBUG
                    Console::WriteLine("[success] return type verified marshal to {0}", maa->Value);
                    #endif
                }
            }
        }
        // check udtreturn, since UDTReturn is a modifier not attribute,
        // we have to do it this way....not that elegant, but.
        array<Type^>^ udtAttr = nullptr;
        if(udtReturn)
        {
            udtAttr = methodInfo->ReturnParameter->GetRequiredCustomModifiers();
            for each (Type^ udtType in udtAttr)
            {
                if (udtType == Runtime::CompilerServices::IsUdtReturn::typeid)
                {
                    #ifdef DEBUG
                    Console::WriteLine(udtType);
                    #endif
                    customAttribute |= CA_UDT;
                }
            }
        }

        if(customAttribute != retAttr->m_customAttributes)
        {
            #ifdef DEBUG
            Console::WriteLine("error: custom attribute miscompare");
            Console::WriteLine("one (0x{0:X})", (int)customAttribute);
            Console::WriteLine("two (0x{0:X})", (int)retAttr->m_paramAttributes);
            #endif
            result = false;
        }
        else
        {
            #ifdef DEBUG
            Console::WriteLine("[success] verified custom attributes for return type");
            #endif
        }

        return result;
    }
};




public value struct RefTest
{
	bool Foo(RefTest ^param, ...array<bool>^) {return true;}
    static void Bar ([MarshalAs(UnmanagedType::LPWStr)] String^ str) {}
    void Monkey (String^ str) {}
    // not using UdtReturn because of value type 
    RefTest ReturnAValue(int) {return RefTest();}
};

int main ()
{
    Harness^ testH;
    try
    {
       testH = gcnew Harness(Assembly::GetExecutingAssembly());
    }
    catch (Exception^ e)
    {
        Console::WriteLine(e);
        return -1;
    }
    bool result = true;
    // name and position
    result = result && testH->VerifyMethodParamOrder(false, 0, "RefTest", "Foo", %NamePos("param", 1), %NamePos("__unnamed001", 2));
    result = result && testH->VerifyMethodParamOrder(false, 0, "RefTest", "Bar", %NamePos("str", 1));
    result = result && testH->VerifyMethodParamOrder(false, 0, "RefTest", "ReturnAValue", %NamePos("", 1));

    // custom attributes
    ParamVer ^paramVerBlank = gcnew ParamVer(ParameterAttributes::None,0,(UnmanagedType)0);
    result = result && testH->VerifyMethodParamCA(false, 0, 0, "RefTest", "Foo", 
                                paramVerBlank, 
                                %ParamVer(ParameterAttributes::None,CA_ParamArray,(UnmanagedType)0));
    result = result && testH->VerifyMethodParamCA(false, 0, 0, "RefTest", "Bar", 
	                        	%ParamVer(ParameterAttributes::HasFieldMarshal,CA_Marshal,UnmanagedType::LPWStr)); 
                                testH->VerifyMethodParamCA(false, 0, 0, "RefTest", "ReturnAValue", 
                                paramVerBlank);

    // use function pointer to execute the methods 
    // to ensure marhsalling is correct
    typedef void(*FP)(String^);
    RefTest rt;
    rt.Bar("hello");
    FP functionPtr = &(rt.Bar);

    return result ? 0 : 1;
    
}


