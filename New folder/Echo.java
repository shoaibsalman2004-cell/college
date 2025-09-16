import.java.util.Scanner;
public class Echo{
    public static void main (String[]args){
        String inData;
        Scanner sc=new Scanner(System.in);
        System.out.println("Enter Data:");
        inData=sc.nextline();
        System.out.println("Your Data is:"+inData);
    }
}