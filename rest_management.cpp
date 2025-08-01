#include <iostream>
#include <fstream>
#include <windows.h>
#include <vector>
#include <iomanip>
 

using namespace std;
const float GST = 0.18;
 
class item  
{
    public:
    string id;
    string name;
    float price;
    string category;
    friend ostream& operator<<(ostream& output, item&obj);
};
ostream& operator<<(ostream& output, item&obj)
{
    output << left << setw(10) << obj.id << setw(30) << obj.name << setw(10) << obj.price <<" Rs"<< endl;
    return output;
}
class cart : public item
{
    public:
    int qty;    
    cart()
    {
        this->qty = 0;
        this->id ="No_Id";   
    }

    cart(int qty , string id  )
    {
        this->qty = qty;
        this->id =id;   
    }
};
class buffet
{
    float vegplate;
    float nonvegplate;

    int vppl;
    int nvppl;
    public:
    buffet()
    {
        vegplate = 550;
        nonvegplate = 700;
        vppl = 0;
        nvppl = 0;
    }
    void get_people()
    {
        display_buffet();
        //number of people
        //estimated price
        //do you want to submit//yes->bill
        //else nobill...exit
        cout<<"Enter  number of vegetarians :";
        cin>>vppl;
        cout<<"Enter number of non-vegtarians: ";
        cin>>nvppl;
        float Estimated_price = vegplate*vppl + nonvegplate*nvppl;
        cout<<"Estimated price(including GST) : "<<Estimated_price <<" Rs"<<endl;
        cout<<"Do you want to continue? (0 for No/1 for Yes): ";
        int ch;
        cin>>ch;
        if(ch==1)
        {
            cout<<"---------FINAL BILL---------\n";
            cout<<"TOTAL NUMBER OF PEOPLE: "<<vppl+nvppl<<'\n';
            cout<<"NUMBER OF VEGETARIANS: "<<vppl<<'\n';
            cout<<"NUMBER OF NON-VEGETARIANS: "<<nvppl<<'\n';
            cout<<"TOTAL AMOUNT: "<<Estimated_price<<endl;
            cout<<"GST : 18%\n";
            cout<<"GRAND AMOUNT(TO BE PAID) :"<<Estimated_price*(1.18)<<" Rs\n(Inclusive of all taxes)\n"<<endl;
        }  
         



    }
    void display_buffet()
    {
        cout<<"Buffet prices: \n";
        cout<<"Price per veg plate is : "<<vegplate<<"\nPrice per non-veg plate is: "<<nonvegplate<<endl;
    
    }


};


class admin 
{
    
    vector<item> menu;
    friend class dine ;    
    string password;
    string username;
    bool authorized;
    public:
    admin()
    {
        authorized = false;
        ifstream in("Credentials.txt");
        getline(in,username);
        getline(in,password);  
        preset_menu();   

    }
    
    void preset_menu();

    inline int menu_size()
    {
        return menu.size();
    }

    void add_new_item();
    void remove_item();
    void update_item();
    void display_menu();
    void search_item();
    friend ostream& operator <<(ostream& output,admin obj);
    void login()
    {
        //Login to enter into admin portal
        int count=0;
        
        tryagain:
        count++;
        string uname,pwd;
        cout<<"PLEASE LOGIN IN - ENTER YOUR CREDENTIALS\n";
        cout<<"\nEnter the username: ";
        cin>>uname;
        cout<<"\nEnter the password: ";
        cin>>pwd;
        if(password == pwd and username == uname)
        {
            cout<<"✓ Logged in Successfully ! ✓ \n";
            authorized = true;
        }
        else
        {
            cout<<"  Invalid Username/Password !  \n";
            cout<<"please enter correct login credentials\n";
            if(count<=3)
            {
                goto tryagain;
            }
            else{
                cout<<"Login failed!\n";
                return;
            }
        }

    }
    
    void admin_functionality()
    {
        login();
        if(authorized)
        {
        int ch=0;        
        while(1)
        {       
            
            cout<<"\n-------------------------------------\nADMIN PORTAL MENU\n-------------------------------------";
            cout<<"\n\t\t\t1: ADD FOOD ITEM\n\t\t\t2: REMOVE FOOD ITEM\n\t\t\t3: UPDATE FOOD ITEM\n\t\t\t4: SHOW RESTAURANT MENU\n\t\t\t5: SEARCH ITEM\n\t\t\t6: EXIT\n-------------------------------------\n";
            cout<<"\n\t\t\tENTER YOUR CHOICE: ";
            cin>>ch;
 
            switch(ch)
            {
                case 1:
                    system("CLS");
                    add_new_item(); 
                    break;
                case 2:
                    system("CLS");
                    remove_item();
                    break;
                case 3:
                    system("CLS");
                    update_item();
                    break;
                case 4:
                    system("CLS");
                    display_menu();
                    break;
                case 5:
                    system("CLS");
                    search_item();
                    break;
                case 6:
                    system("CLS");
                    return ;
                    break;
                default:
                    system("CLS");
                    cout<<"ENTER A VALID CHOICE!\n";
                    break;



            }
        }
        }

        else
        {
            return;
        }
    
    }
    //friend void admin_functionality(admin obj);
};
void admin :: preset_menu()
{
    item temp;
    temp.id = "1v";
    temp.name = "Chilli Paneer";//starter
    temp.price = 250;
    temp.category = "v";
    menu.push_back(temp);
    temp.id = "2v";
    temp.name = "Tandoor Roti";
    temp.price = 150;
    temp.category = "v";
    menu.push_back(temp);
    temp.id = "3v";
    temp.name = "Veg Himalaya";
    temp.price = 335;
    temp.category = "v";
    menu.push_back(temp);
    temp.id = "4v";
    temp.name = "Veg Biryani";
    temp.price = 400;
    temp.category = "v";
    menu.push_back(temp);
    temp.id = "5v";
    temp.name = "Chinese";
    temp.price = 350;
    temp.category = "v";
    menu.push_back(temp);
 
    temp.id = "1nv";
    temp.name = "Chicken Biryani";
    temp.price = 250;
    temp.category = "nv";
    menu.push_back(temp);
    temp.id = "2nv";
    temp.name = "Chicken Tandoori";
    temp.price = 150;
    temp.category = "nv";
    menu.push_back(temp);
    temp.id = "3nv";
    temp.name = "Fish Curry";
    temp.price = 335;
    temp.category = "nv";
    menu.push_back(temp);
    temp.id = "4nv";
    temp.name = "Prawns";
    temp.price = 400;
    temp.category = "nv";
    menu.push_back(temp);
    temp.id = "5nv";
    temp.name = "Chicken curry";
    temp.price = 350;
    temp.category = "nv";
    menu.push_back(temp);
}

 
void admin :: add_new_item()
{
    item temp;
    cout << "Enter Item-id: ";
    cin >> temp.id;
    cout<< "Enter Item-name: ";
    cin >> temp.name;
    cout<<"Enter price: ";
    cin >> temp.price;
    if(temp.price <= 0)
    {
        throw invalid_argument("Price cannot be zero!\n");
    }
    cout<<"Enter category: ('v' for veg or 'nv' for non-veg)\n";
    cin>>temp.category;
    cout<<"Adding item: "<<temp.id<<" to menu... \n";
    menu.push_back(temp);
    

}
void admin :: remove_item()
{
    item temp;
    string id;
    cout << "Enter Item-id to remove the item: ";
    cin >>  id;
    for(int i=0;i<menu.size();i++)
    {
        if(menu[i].id == id)
        {
            temp = menu[i];
            menu.erase(menu.begin()+i);
            cout<<"Item: "<<temp.id<<" removed from the menu\n";
            break;
        }
    }
    
     
}
void admin :: update_item()
{

    string id;
    cout << "Enter Item-id to update the item: ";
    cin >>  id;
    for(int i=0;i<menu.size();i++)
    {
        if(menu[i].id == id)
        {
            cout<<"Enter updated item id: ";
            cin>>menu[i].id;
            cout<<"Enter updated item-name: ";
            cin>>menu[i].name;
            cout<<"Enter updated price: ";
            cin>>menu[i].price;
            cout<<"Enter updated item-category - ('v' for veg or 'nv' for non-veg) : ";
            cin>>menu[i].category;
            cout<<endl<<"Item updated successfully\n";
            break;
        }
    }

}
void admin :: display_menu()
{
    if(!menu.size())
    {
        cout<<"Empty menu!\nPlease add food items to it\n";
        return;
    }

    cout << "\n------------------------------------------------------\n";
    cout << "                 MENU                 \n";
    cout << "------------------------------------------------------\n";
    cout << left << setw(10) << "ITEM-ID" << setw(30) << "NAME" << setw(20) << "PRICE" << endl;
    cout << "------------------------------------------------------\n\t\t  VEG DISHES\n";
    cout << "------------------------------------------------------\n";

    for(item x : menu)
    {
        if(x.category == "v")
            cout << x;
    }
    cout << "------------------------------------------------------\n\t\t  NON-VEG DISHES\n";
    cout << "------------------------------------------------------\n";
    for(item x : menu)
    {
        if(x.category == "nv")
            cout << x;
    }

    cout << "------------------------------------------------------\n";
}
void admin :: search_item()
{
    string id;
    bool found = false;
    cout<<"Enter item-id to be searched: ";
    cin>>id;
    for(int i=0;i<menu.size();i++)
    {
        if(menu[i].id == id)
        {
            found = true;
            cout<<menu[i];
            break;
        }
        if(!found)
        {
            cout<<"Item not found!\n";
        }
    }
}



class dine 
{   
    vector <cart> my_Cart;

   
    float total_price;
    bool offer_availed ;
    int discount ;
    string payment_mode;

    public:
    
    dine()
    {
        float total_price = 0 ;
        bool offer_availed = false ;//initially no offered is availed
        float discount = 0;//percentage
        payment_mode = "Not selected yet!";
    }
    dine(int discount)// on special occasions like festivals discount is given to the customer
    {
        float total_price = 0 ;
        this->discount = discount;
        offer_availed =  true;
        payment_mode = "Not selected yet!";
    }
    

    void add_item(admin obj)
    {
        
        obj.display_menu();          
        string Id; 
        int Qty;       
        cout << "Enter Item-id: ";
        cin >> Id;
        cout<<"Enter Qty: ";
        cin >> Qty;
        if(Qty<=0)
        {
            throw invalid_argument("Quantity cannot be zero or less than it!");
        }
        cart t(Qty,Id);
        int index = search_item(Id, obj);
        t.category = obj.menu[index].category;
        t.name = obj.menu[index].name;
        cout<<"Item added to cart\n";
        my_Cart.push_back(t);
    }
    void remove_item(admin obj)
    {
        show_cart();
        
        string Id;
        int Qty;
        cout << "Enter Item-id to remove the item from the Cart: ";
        cin >>  Id;
 
        cout<<"Enter quantity to be removed: ";
        cin >> Qty;
        
        for(int i=0;i<my_Cart.size();i++)
        {
            if(my_Cart[i].id == Id)
            {      
                    if(Qty > my_Cart[i].qty)
                    {
                        throw out_of_range("Number of items to be removed exceeding the range!!");
                    }
                    my_Cart[i].qty -= Qty;
                    cout<<"Item: "<<Id<<" removed from the Cart!\n";
                    break;
                
                my_Cart.erase(my_Cart.begin()+i);
                cout<<"Item: "<<Id<<" removed from the Cart!\n";
                break;
            }
        }
    }
    void show_cart()
    {
        cout << left << setw(10) << "ITEM-ID" << setw(30) << "NAME" << setw(20) << "PRICE PER PLATE" << setw(10) << "QTY" << setw(15) << "PRICE" << endl;
        cout << "---------------------------------------------------------------------------\n";

        for (cart x : my_Cart)
    {
        cout << left << setw(10) << x.id << setw(30) << x.name << setw(20) << x.price << setw(10) << x.qty << setw(15) << (x.qty * x.price) << endl;
    }
    cout << "---------------------------------------------------------------------------\n";
    }

    
    #include <iomanip> // Include the iomanip library for formatting

    void generate_bill(admin obj)
    {
        float total_price = 0;
        for(int i = 0; i < my_Cart.size(); i++)
        {
            total_price += my_Cart[i].qty * my_Cart[i].price;
        }
    
        cout << "\n--------------------------------------\n";
        cout << "               BILL                 \n";
        cout << "--------------------------------------\n";
        cout << left << setw(10) << "ITEM-ID" << setw(30) << "NAME" << setw(20) << "PRICE" << endl;
        cout << "--------------------------------------\n";
    
        for(cart x : my_Cart)
        {
            cout << left << setw(10) << x.id << setw(30) << x.name << setw(20) << x.price << endl;
        }
    
        cout << "--------------------------------------\n";
        cout << "CUMULATIVE AMOUNT: " << total_price << " Rs" << endl;
        cout << "GST: 18%\n";
        total_price *= 1.18;
        cout << "TOTAL AMOUNT: " << total_price << " Rs" << endl;
    
        check_offer();
        float discounted_amount = total_price * 0.01 * discount;
        cout << "AMOUNT TO BE PAID: " << discounted_amount << " Rs" << endl;
        cout << "--------------------------------------\n";
    }

    int search_item(string Id,admin obj)
    {
        int pos;
        for(int i=0;i<obj.menu.size();i++)
        {
            if(Id == obj.menu[i].id )
            {
                return i;
            }
        }
        return -1;
    }
    void check_offer()
    {     
       
        if(total_price >= 4000)
        {
            offer_availed = true;
            cout<<"DISCOUNT: 25% OFF\n";
            discount = 25; // 25 percent;
        } 
        else if(total_price <4000 && total_price >= 2500)
        {
            offer_availed = true;
            cout<<"DISCOUNT: 10% OFF\n";
            discount = 10 ;// 10 percent;
        }
        

    }

    void dine_functionality(admin a)
    {
        
        int ch=0;    
        while(1)
        {       
        
            cout << "\n-------------------------------------\n";
            cout << "          DINE PORTAL MENU           \n";
            cout << "-------------------------------------\n";
            cout << "1: ADD FOOD ITEM TO CART\n";
            cout << "2: REMOVE FOOD ITEM FROM CART\n";
            cout << "3: SHOW RESTAURANT MENU\n";
            cout << "4: SHOW MY TRAY\n";
            cout << "5: GENERATE BILL\n";
            cout << "6: CHECK OFFERS\n";
            cout << "7: EXIT\n";
            cout << "-------------------------------------\n";
            cout << "ENTER YOUR CHOICE: ";
            cin >> ch;

            
            switch(ch)
            {
                case 1:
                    system("CLS");
                    add_item(a);
                    break;
                case 2:
                    system("CLS");
                    remove_item(a);
                    break;
                case 3:
                    system("CLS");
                    a.display_menu();
                    break;
                case 4:
                    system("CLS");
                    show_cart();
                    break;
                
                case 5:
                    system("CLS");
                    generate_bill(a);
                    break;
                
                case 6:
                    system("CLS");
                    check_offer();
                    break;
                case 7:
                    system("CLS");
                    return;

                default:
                    system("CLS");
                    cout<<"ENTER A VALID CHOICE!\n";
                    break;



            }
        }
    }
    
     
    
}; 

void displayIntro() {
      // Clear the console screen
    cout << "---------------------------------------------------------" << endl;
    cout << "          Welcome to Our Restaurant Billing System         " << endl;
    cout << "---------------------------------------------------------" << endl;
    cout << "  Indulge in the Culinary Delights of Our Exquisite Menu  " << endl;
    cout << "  Where Every Dish is Crafted with Passion and Precision   " << endl;
    cout << "---------------------------------------------------------" << endl;
    cout << "   Experience the Perfect Blend of Taste, Quality, and    " << endl;
    cout << "                   Exceptional Service                     " << endl;
    cout << "---------------------------------------------------------" << endl;
    cout << "             Your Memorable Dining Experience              " << endl;
    cout << "                 Starts Right Here!                        " << endl;
    cout << "---------------------------------------------------------" << endl;
    cout << endl;
}

int main()
{
    int ch = 0;
    admin admin_instance;
    dine dine_instance;
    buffet buffet_instance;
    try
    {
        while (1)
        {
            displayIntro();
            cout << "\nENTER 1 TO OPEN ADMIN PORTAL\nENTER 2 TO OPEN BILLDESK\nENTER 3 TO EXIT\n\n";
            cout << "ENTER HERE: ";
            cin >> ch;
            string sub_ch;
            switch (ch)
            {
            case 1:
                system("CLS");
                admin_instance.admin_functionality();
                break;
            case 2:
                system("CLS");
                cout << "ENTER 'DINE' TO DINE AND 'BUFFET' FOR BUFFET\n";
                cout << "ENTER '0' TO MAIN MENU\n";
                cin >> sub_ch;
                if (sub_ch == "DINE")
                {
                    system("CLS");
                    dine_instance.dine_functionality(admin_instance);
                }
                else if (sub_ch == "0")
                {
                    system("CLS");
                    break;
                }
                else if (sub_ch == "BUFFET")
                {
                    system("CLS");
                    buffet_instance.get_people();
                    return 0;
                }
                else
                {
                    cout << "ENTER CORRECT CHOICE!\n";
                }
                break;
            case 3:
                system("CLS");
                return 0;
                break;
            default:
                system("CLS");
                cout << "Enter valid choice!\n";
                break;
            }
        }
    }

    catch(invalid_argument &msg)
    {
        cout<<msg.what()<<'\n';
    }
    catch(out_of_range &msg)
    {
        cout<<msg.what()<<'\n';
 
    }   

}