import java.util.*; 

class Address{
    private String city;
    private String road;
    private double longitude;
    private double latitude;
    Address(String city,String road,double longi,double lati){
        this.city=city;
        this.road=road;
        this.longitude=longi;
        this.latitude=lati;
    }

    double getDistance(Address current){
        return Math.sqrt((this.longitude-current.longitude)*(this.latitude-current.latitude));
    }

    String getAddress(){
        return city + " " + road;
    }
}

class User{
    String id;
    String name;
    String number;
    User(String name,String number){
        this.id=UUID.randomUUID().toString();
        this.name=name;
        this.number=number;
    }

    String getName(){
        return name;
    }

    String getNumber(){
        return number;
    }
}

class Customer extends User{
    Address address;

    Customer(String name,String number,Address address){
        super(name, number);
        this.address=address;
    }

    Address getAddress(){
        return address;
    }
}

class DeliveryAgent extends User{
    Address address;
    boolean isAvailable;
    DeliveryAgent(String name,String number,Address address){
        super(name, number);
        this.address=address;
        isAvailable=true;
    }

    Address getAddress(){
        return address;
    }
    void changeAvl(boolean newAvailabality){
        this.isAvailable=newAvailabality;
    }

    public synchronized boolean getAvilability(){
        return isAvailable;
    }

    void setNewLoc(Address newAddress){
        this.address=newAddress;
    }

    Address getCurLoc(){
        return address;
    }
}

class MenuItem{
    String id;
    String name;
    boolean isAvailable;
    double price;

    MenuItem(String name,boolean isAvailable,double price){
        this.id=UUID.randomUUID().toString();
        this.name=name;
        this.isAvailable=isAvailable;
        this.price=price;
    }

    public String getId(){
        return id;
    }

    void getMenuItem() {
        String menu= "Name: " + name + ", Price: " + price;
        System.out.println(menu);
    }
}

class Menu{
    String id;
    private Map<String,MenuItem> items= new HashMap<>();

    void addItem(MenuItem item){
        items.put(item.getId(),item);
    }
}

class Restaurant{
    private final String id;
    private final String name;
    private final Address address;
    private final Menu menu;

    public Restaurant(String name, Address address) {
        this.id = UUID.randomUUID().toString();
        this.name = name;
        this.address = address;
        this.menu = new Menu();
    }
    public void addToMenu(MenuItem item) { this.menu.addItem(item); }

    public String getId() { return id; }
    public String getName() { return name; }
    public Address getAddress() { return address; }
    public Menu getMenu() { return menu; }
}


class FoodService{
    public static FoodService instance;
    private FoodService(){}

    public static synchronized FoodService getInstance(){
        if(instance==null){
            instance=new FoodService();
        }
        return instance;
    }


}

public class Swiggy {
    public static void main(String[] args) {
        System.out.println("Yo comes in main");
    }
}
