import java.util.*;

enum DRIVERAVILABILITY{
    BUSY,
    IDLE
}

enum RIDESTATUS{
    REQUESTED,
    ACCEPTED,
    ONGOING,
    COMPLETED,
    CANCELLED,
}

enum PAYMENTSTATUS{
    PENDING,
    COMPLETED,
    FAILED
}

interface Payment{
    void processPayment(double amount);
}

class UpiPay implements Payment{
    @Override 
    public void processPayment(double amount){
        System.out.println("payment is processed via UPI " + amount);
    }
}

class CrediCard implements Payment{
    @Override 
    public void processPayment(double amount){
        System.out.println("payment is processed Credit card "+ amount);
    }
}


class Location{
    double longitute;
    double latitute;
    Location(double longitute,double latitude){
        this.latitute=latitude;
        this.longitute=longitute;
    }

    public double getLongitude(){
        return longitute;
    }

    public double getLatitude(){
        return latitute;
    }

    public double calculateDistane(Location current){
        return 10;
    }


}

class Ride{
    String id;
    Rider rider;
    Driver driver;
    final Location source;
    final Location destination;
    PAYMENTSTATUS payStatus;
    double fare;
    RIDESTATUS status;

    Ride(String id,Rider rider,Location source,Location destination){
        this.id=id;
        this.status=RIDESTATUS.REQUESTED;
        this.rider=rider;
        this.destination=destination;
        this.source=source;
        this.payStatus=PAYMENTSTATUS.PENDING;
    }

    void setFare(double fare){
        this.fare=fare;
    }

    double getFare(){
        return fare;
    }

    void setPayStatus(PAYMENTSTATUS newStatus){
        payStatus=newStatus; 
    }

    void setStatus(RIDESTATUS newStatus){
        status=newStatus;
    }

    void setDriver(Driver currentDriver){
        driver=currentDriver;
        setStatus(RIDESTATUS.ACCEPTED); 
        System.out.println("yo order is confirmed");
    }

    Driver getDriver(){
        return driver;
    }

}

class User{
    String id;
    String name;
    String contact;

    User(String id,String name,String contact){
        this.id=id;
        this.name=name;
        this.contact=contact;
    }
    
    String getId(){
        return id;
    }
    String getName(){
        return name;
    }
    String getContact(){
        return contact;
    }
}

class Rider extends User{
    Ride currRide;
    Rider(String id,String name,String contact){
        super(id,name,contact);
    }
}

class Driver extends User{ 
    DRIVERAVILABILITY isDriveravilability;
    Location location;
    Ride currentRide;
    Driver(String id,String name,String contact){
        super(id,name,contact);
        isDriveravilability=DRIVERAVILABILITY.IDLE;
    }

    void updateLocation(Location newLocation){
        location=newLocation;
    }

    void setAvailability(DRIVERAVILABILITY newAvailabality){
        isDriveravilability=newAvailabality;
    }

    void setRide(Ride ride){
        currentRide=ride;
        setAvailability(DRIVERAVILABILITY.BUSY);
        location=ride.destination;
    }
}

class UberRideApp {
    private static UberRideApp instancUberRideApp;
    private HashMap<String,Driver>drivers=new HashMap<>();
    private HashMap<String,Rider>riders=new HashMap<>();
    private HashMap<String,Ride>rides=new HashMap<>();
    private HashMap<String, Double>earning=new HashMap<>();

    private UberRideApp(){}
    public static synchronized UberRideApp getInstance(){
        if(instancUberRideApp==null){
            instancUberRideApp=new UberRideApp();
        }
        return instancUberRideApp;
    } 

    public Driver registerDriver(String name,String contact){
        String id=UUID.randomUUID().toString();
        Driver newDriver=new Driver(id,name,contact);
        earning.put(id,(double)0);
        drivers.put(id,newDriver);
        return newDriver;
    }

    public Rider registerRider(String name,String contact){
        String id=UUID.randomUUID().toString();
        Rider newRider=new Rider(id,name,contact);
        riders.put(id, newRider);
        return newRider;
    }

    public Ride requestRide(Rider rider,Location source,Location destination){
        String id=UUID.randomUUID().toString();
        Ride newRide=new Ride(id,rider,source,destination);
        double distance=source.calculateDistane(destination);
        newRide.setFare(distance*10);
        for(String key:drivers.keySet()){
            if(drivers.get(key).isDriveravilability.equals(DRIVERAVILABILITY.IDLE)){
                newRide.setStatus(RIDESTATUS.ACCEPTED);
                newRide.setDriver(drivers.get(key));
                drivers.get(key).setRide(newRide);
                break;
            }
        }
        rides.put(id, newRide);
        return newRide;
    }

    public void completeRide(Ride ride,Payment pay){
        pay.processPayment(ride.fare); 
        String id=ride.getDriver().id;
        earning.put(ride.getDriver().id,earning.get(id)+ride.fare);
        drivers.get(id).setAvailability(DRIVERAVILABILITY.IDLE);
        ride.setPayStatus(PAYMENTSTATUS.COMPLETED);
    }
}

public class UberApp {

    public static void main(String[] args) {
        // Your application's logic goes here
        UberRideApp app=UberRideApp.getInstance();

        Rider  rider1=app.registerRider("Alice", "99999");
        Driver driver1 = app.registerDriver("Bob", "88888");
        System.out.println(driver1.toString());
        Location l1=new Location(1234,3456);
        Location l2=new Location(4567,8282);
        Ride newRide=app.requestRide(rider1,l1,l2);
        Payment newPayment=new UpiPay();
        app.completeRide(newRide, newPayment);
        System.out.println(newRide.toString());
        System.out.println("Hello from Java!"); 
    }
}