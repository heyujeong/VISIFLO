<%@page import="visiflo.visifloDo"%>
<%@page import="java.util.ArrayList"%>
<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8"%>
<%@ taglib uri="http://java.sun.com/jsp/jstl/core" prefix="c" %>
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<title>Insert title here</title>
<%-- <link href="<!-- CSS only -->"> --%>
<link href="https://cdn.jsdelivr.net/npm/bootstrap@5.1.3/dist/css/bootstrap.min.css" 
rel="stylesheet" 
integrity="sha384-1BmE4kWBq78iYhFldvKuhfTAU6auU8tT94WrHftjDbrCEXSU1oBoqyl2QvZ6jIW3" 
crossorigin="anonymous">
<link rel="styleShhet" href="style.css">
</head>
<body>
<jsp:useBean id="vdao" class="visiflo.visifloDao" />
<%
	ArrayList<visifloDo> vList = vdao.getAllWifi(); //전체 주소록 가져옴
%>
<p class="text-center fs-1 fw-bold">VISIFLO</p>
<hr>
<div class="container border list-container">

<center>
<table class="table table-hover" align="center">
  <thead>
    <tr>
      <th rowspan="2">date</th>
      <th rowspan="2">time</th>
      <th colspan="4"><center>maccount</center></th>
    </tr>
    <tr>
      <th scope="col">S00</th>
      <th scope="col">S01</th>
      <th scope="col">S02</th>
      <th scope="col">S03</th>
    </tr>
  </thead>
  <tbody>
  <%
	for (int i = 0; i < vList.size(); i++){
		visifloDo vbean = vList.get(i);
		%>
	<tr>
		<td><%=vbean.getDate() %></td>
		<td><%= vbean.getEvery10() %></td>
		
		
		<td>
		<%
		if (vbean.getNode().equals("S00")){
		%>
					<%= vbean.getMaccount() %>		
		<%
		}
		%> 
		</td> 
	 	<td>		
		<%
		if (vbean.getNode().equals("S01")){
		%>
					<%= vbean.getMaccount() %>
		<%
			} 
		%>
		</td>
		
		<td>
		<%
		if (vbean.getNode().equals("S02")){
		%>
					<%= vbean.getMaccount() %>	
		<%
			} 
		%>
		</td>
		
		<td>	
		<%
		if (vbean.getNode().equals("S03")){
		%>
					<%= vbean.getMaccount() %>
		<%
			} 
		%>
		</td>
	</tr>	
<%	
	}
%>
  </tbody>
</table>






</div>
</center>

</body>
</html>