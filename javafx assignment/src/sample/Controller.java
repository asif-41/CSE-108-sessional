/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package sample;

import java.io.File;
import java.io.IOException;

import javafx.scene.control.Button;
import javafx.scene.control.ListView;
import javafx.stage.FileChooser;
import java.util.Scanner;
import java.util.TreeMap;
import javafx.event.ActionEvent;
import javafx.fxml.FXML;

import javax.swing.*;
import java.util.HashMap;
import java.util.Map;


public class Controller {

    @FXML
    Button update,choose;

    @FXML
    ListView list;

    Map<String,Integer> ara = new HashMap<>();

    @FXML
    void button1Action(ActionEvent event)throws IOException
    {
        FileChooser input = new FileChooser();
        File file = input.showOpenDialog(null);

        String haha;
        String a,b;

        a = file.getName();
        b = file.getAbsolutePath();

        haha = a.substring( a.length() - 4, a.length() );

        if( haha.compareTo(".txt") != 0 ) JOptionPane.showMessageDialog(null,"Please, enter a .txt file");
        else calculate(a,b);
    }

    @FXML
    void button2Action()throws IOException
    {
        FileChooser input = new FileChooser();
        File file = input.showOpenDialog(null);

        String haha;
        String a,b;

            a = file.getName();
            b = file.getAbsolutePath();

            haha = a.substring( a.length() - 4, a.length() );

            if( haha.compareTo(".txt") != 0 ) JOptionPane.showMessageDialog(null,"Please, enter a .txt file");
            else {
                ara.clear();
                calculate(a,b);
            }
    }

    void calculate(String first,String second) throws IOException
    {
        File file = new File(second);
        list.getItems().clear();

        try (Scanner ip = new Scanner(file)) {
            Scanner bleh = ip.useDelimiter("[^A-Za-z]+");

            while(ip.hasNext())
            {
                String lol = ip.next();
                Integer cnt = ara.get(lol);

                if(cnt != null) cnt++;
                else cnt = 1;

                ara.put(lol,cnt);

                System.out.println(lol);
            }
        }
        list.getItems().addAll(ara.entrySet());
    }
}