//remark:C++/CLI named overriding of accessors
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System::Collections::Generic;

generic<class T> public ref struct list : IEnumerable<T>
{
        ref struct node
        {
                node(T t);
                
                node^ next;
                T elem;
        };



        list();

        void insert(T t);

        virtual IEnumerator<T>^ GetEnumerator();
        
        virtual System::Collections::IEnumerator^ GetEnumerator2() new sealed = System::Collections::IEnumerable::GetEnumerator;

        property int Length
        {
                int get() { return length; }
        }

        ref struct enumerator : IEnumerator<T>
        {
                enumerator(list<T>^);

                virtual bool MoveNext();

                property T Current
                {
                        virtual T get() { return cursor -> elem; }
                }
                property Object^ Current2
                {
                        virtual Object^ get() new sealed = System::Collections::IEnumerator::Current::get { return cursor -> elem; }
                }

                virtual void Reset()
                {
                }
                ~enumerator();

                node^ cursor;
                bool is_initialized;
        };



        int length;
        node^ root;
        node^ cursor;
};
