#include <iostream>
#define inf 999999999
using namespace std;

class stack{

    int i,j,k,p,ret;
    int *num,size,cnt;

public:
    stack()
    {
        size=0;
        cnt=0;
    }

    stack(int n)
    {
        n % 10 == 0 ? k=n : k=((n+10)/10)*10;

        cnt=0;
        size = k;
        num=new int[k];
    }

    stack(const stack &a)
    {
        cnt=a.cnt;
        size=(cnt/10)*10;
        if(cnt % 10 != 0) size += 10;

        num=new int[size];

        for(i=0;i<cnt;i++) num[i]=a.num[i];
    }

    void push(int n)
    {
        if(cnt==size) resize(1);
        num[cnt++]=n;
    }

    void push(int a[],int len)
    {
        for(i=0;i<=len;i++) push(a[i]);
    }

    void push(stack a)
    {
        int len=a.getSize();
        for(i=0;i<len;i++) push(a.pop());
    }

    int pop()
    {
        if(cnt==0)
        {
            cout << "stack is empty" << endl;
            return inf;
        }
        else
        {
            ret=num[--cnt];
            if(cnt % 10 == 0) resize(-1);
            return ret;
        }
    }

    int top()
    {
        if(cnt==0)
        {
            cout << "stack is empty" << endl;
            return inf;
        }
        else return num[cnt-1];
    }

    int getSize()
    {
        return cnt;
    }

    double similarity(stack a)
    {
        k=0;
        p=a.getSize();
        cnt < p ? j=cnt : j=p;

        for(i=0;i<j;i++)
        {
            if(a.pop() == num[cnt-1-i]) k++;
        }
        return k/( (p + cnt) / 2.0 );
    }

    void resize(int key)        //key=1 means resize when adding, key=-1 means resize when removing
    {
        int *var=new int[cnt];

        for(i=0;i<cnt;i++) var[i]=num[i];

        key==1 ? size += 10 : size -= 10;
        num=new int[size];

        for(i=0;i<cnt;i++) num[i]=var[i];
        delete var;
    }

    ~stack()
    {
        delete num;
        cnt=0;
        size=0;
    }

};

int main()
{
    stack mainStack,*tempStack;
    int m,*a,n,i,v;

    while(1)
    {
        cout << "Commands:" << endl;
        cout << "1: Push an element       5: Top" << endl;
        cout << "2: Push an array         6: Size" << endl;
        cout << "3: Push a stack          7: Similarity" << endl;
        cout << "4: Pop                   8: Exit" << endl;

        cin >> m;

        if(m==8) break;
        else if(m==6) cout << "Size of main stack: " << mainStack.getSize() << endl;
        else if(m==4)
        {
            v=mainStack.pop();

            if(v != inf) cout << "popped from main stack: " << v << endl;
        }
        else if(m==5)
        {
            v=mainStack.top();

            if(v != inf) cout << "Value at top of main stack: " << mainStack.top() << endl;
        }
        else if(m==1)
        {
            cout << "Enter the value to push " ;
            cin >> n;
            mainStack.push(n);
        }
        else if(m==2)
        {
            cout << "Enter size of array to push " ;
            cin >> n;

            a=new int[n+1];

            cout << "Enter the elements: " ;
            for(i=0;i<=n;i++) cin >> a[i];
            mainStack.push(a,n);
        }
        else if(m==3 || m==7)
        {
            cout << "Enter size of stack " ;
            cin >> n;

            tempStack=new stack(n+1);

            cout << "Enter the elements: " ;
            for(i=0;i<=n;i++)
            {
                cin >> v;
                tempStack->push(v);
            }

            if(m==3) mainStack.push(*tempStack);
            else cout << "Similarity : " << mainStack.similarity(*tempStack) << endl;

            delete tempStack;
        }
        cout << endl;
    }

    return 0;
}
