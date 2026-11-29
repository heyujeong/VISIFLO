package visiflo;

import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;

import javax.naming.Context;
import javax.naming.InitialContext;
import javax.sql.DataSource;


public class visifloDao {
	String id = System.getenv("VISIFLO_DB_USER");
	String password = System.getenv("VISIFLO_DB_PASSWORD");
	String url = System.getenv("VISIFLO_DB_URL");
	
	private boolean hasDbConfig() {
		return id != null && password != null && url != null;
	}
	
	Connection conn=null;
	PreparedStatement pstmt=null;
	ResultSet rs=null;

	public void connection_Pool() {
		try {
			Context initctx = new InitialContext();
			//Context.xml ����
			Context envctx=(Context) initctx.lookup("java://comp/env");
			//jdbc/poll Ŀ�ؼ� Ǯ�� ����
			DataSource ds = (DataSource) envctx.lookup("jdbc/pool");
			//���� Ŀ�ؼ� Ǯ���� 1���� Ŀ�ؼ� ������
			conn= ds.getConnection();
			System.out.println("connetion_Pool() ó�� ����!!");
			
		} catch (Exception e) {
			e.printStackTrace();
		}
	
	}
	public void connection() {
		//1. ����̹� �ε�
		try {
			if (!hasDbConfig()) {
				throw new IllegalStateException("Set VISIFLO_DB_USER, VISIFLO_DB_PASSWORD and VISIFLO_DB_URL.");
			}
			Class.forName("com.mysql.jdbc.Driver");
			//2. �����ͺ��̽� ����
			conn=DriverManager.getConnection(url,id,password);
			System.out.println("�����ͺ��̽� ���� �Ϸ�!!");
			
		} catch (Exception e) {
			e.printStackTrace();
		}
	}
	public void disconnection() {
		if(conn!=null) {
			try {
				conn.close();
				System.out.println("�����ͺ��̽� ���� ����(conn)!!");
			} catch (SQLException e) {
				// TODO Auto-generated catch block
				e.printStackTrace();
			}
		}
		if(pstmt!=null) {
			try {
				pstmt.close();
				System.out.println("�����ͺ��̽� ���� ����(pstmt)!!");
			} catch (SQLException e) {
				// TODO Auto-generated catch block
				e.printStackTrace();
			}
		}
		if(rs!=null) {
			try {
				rs.close();
				System.out.println("�����ͺ��̽� ���� ����(rs)!!");
			} catch (SQLException e) {
				// TODO Auto-generated catch block
				e.printStackTrace();
			}
		}
	}
	
	
	//DB���� ��������
	public ArrayList<visifloDo> getAllWifi(){
		connection_Pool();
		ArrayList<visifloDo> vList = new ArrayList<visifloDo>();
		
		//sql : DB ���� ��ü������ �о����
		String sql = "select*from visiflo.wifidata";
		try {
			pstmt=conn.prepareStatement(sql);
			rs = pstmt.executeQuery();
			while(rs.next()) {
				visifloDo vdo = new visifloDo();
				vdo.setDate(rs.getString(1));
				vdo.setNode(rs.getString(2));
				vdo.setEvery10(rs.getString(3));
				vdo.setMaccount(rs.getInt(4));

				
				vList.add(vdo);
			}
		} catch (SQLException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		disconnection();
		return vList;
	}
}
