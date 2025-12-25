import java.util.*;

//https://github.com/shivam-25/Splitwise-LLD

enum SplitType{
    EQUAL,
    EXACT,
    PERCENT
}



class User{
    private String userId;
    private String name;
    private String phone;

    private Map<String,Double> amountBorrow;
    private Map<String,Double> amountLent;

    User(String name,String phone){
        this.userId=UUID.randomUUID().toString();
        this.name=name;
        this.phone=phone;
        this.amountBorrow=new HashMap<String,Double>();
        this.amountLent=new HashMap<String,Double>();
    }

    public String getUserId() {
        return userId;
    }

    public String getName() {
        return name;
    }

    public String getPhone() {
        return phone;
    }

    public Map<String, Double> getAmountBorrowed() {
        return amountBorrow;
    }

    public Map<String, Double> getAmountLent() {
        return amountLent;
    }

    public void setAmountBorrowed(Map<String, Double> amountBorrowed) {
        this.amountBorrow = amountBorrowed;
    }

    public void setAmountLent(Map<String, Double> amountLent) {
        this.amountLent = amountLent;
    }

    public void updateBorrow(String userId,Double amount){
        if(this.amountBorrow.containsKey(userId)){
            amountBorrow.put(userId,amount+this.amountBorrow.get(userId));
            removeKey(amountBorrow,userId);
        }else{
            amountBorrow.put(userId,amount);
        }
    }

    public void updateLent(String userId,Double amount){
        if(this.amountLent.containsKey(userId)){
            amountLent.put(userId,amount+this.amountLent.get(userId));
            removeKey(amountLent,userId);
        }else{
            amountLent.put(userId,amount);
        }
    }

    private void removeKey(Map<String,Double>cur,String key){
        if(cur.get(key)==0.0){
            cur.remove(key);
        }
    }

}

public class splitwise {
    public static void main(String[] args) {
        
    }
}
